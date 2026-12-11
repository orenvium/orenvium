// Copyright (c) 2016-2022 The Bitcoin Core developers
// Distributed under the MIT software license, see the accompanying
// file COPYING or http://www.opensource.org/licenses/mit-license.php.

#include <bitcoin-build-config.h> // IWYU pragma: keep

#include <wallet/wallettool.h>

#include <common/args.h>
#include <key_io.h>
#include <outputtype.h>
#include <util/fs.h>
#include <util/result.h>
#include <util/translation.h>
#include <wallet/dump.h>
#include <wallet/salvage.h>
#include <wallet/wallet.h>
#include <wallet/walletutil.h>

#include <iostream>
#ifdef WIN32
#include <conio.h>
#else
#include <termios.h>
#include <unistd.h>
#endif

namespace wallet {
namespace WalletTool {

// Read a passphrase from the console with echo disabled, into `out`. Taken from
// stdin (never from argv) so it never enters the shell history. Returns false if
// the user cancels (Ctrl+C/Esc/EOF) or if echo cannot be disabled on an
// interactive terminal (in which case we refuse rather than read it in the clear).
static bool ReadPassphraseNoEcho(const std::string& prompt, SecureString& out)
{
    tfm::format(std::cout, "%s", prompt);
    std::cout.flush();
    out.clear();
#ifdef WIN32
    int ch;
    while ((ch = _getch()) != '\r' && ch != '\n') {
        if (ch == EOF || ch == 3 || ch == 27) { // EOF / Ctrl+C / Esc -> cancel
            tfm::format(std::cout, "\n");
            return false;
        }
        if (ch == 0 || ch == 0xE0) { // function/arrow key: discard its scancode and ignore
            _getch();
            continue;
        }
        if (ch == '\b' || ch == 127) { if (!out.empty()) out.pop_back(); continue; }
        out.push_back(static_cast<char>(ch));
    }
    tfm::format(std::cout, "\n");
    return true;
#else
    const bool tty = isatty(STDIN_FILENO) != 0;
    termios oldt{};
    if (tty) {
        // Interactive terminal: echo MUST be disabled, else refuse.
        if (tcgetattr(STDIN_FILENO, &oldt) != 0) {
            tfm::format(std::cerr, "\nCannot access the terminal to disable echo; aborting.\n");
            return false;
        }
        termios newt = oldt;
        newt.c_lflag &= ~(tcflag_t)ECHO;
        if (tcsetattr(STDIN_FILENO, TCSANOW, &newt) != 0) {
            tfm::format(std::cerr, "\nCannot disable terminal echo; aborting.\n");
            return false;
        }
    }
    // On a non-tty (pipe/file) there is no terminal echo to leak.
    std::getline(std::cin, out);
    const bool ok = !std::cin.fail();
    if (tty) tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    tfm::format(std::cout, "\n");
    return ok; // EOF with no input -> cancel
#endif
}

// The standard wallet deleter function blocks on the validation interface
// queue, which doesn't exist for the bitcoin-wallet. Define our own
// deleter here.
static void WalletToolReleaseWallet(CWallet* wallet)
{
    wallet->WalletLogPrintf("Releasing wallet\n");
    wallet->Close();
    delete wallet;
}

static void WalletCreate(CWallet* wallet_instance, uint64_t wallet_creation_flags)
{
    LOCK(wallet_instance->cs_wallet);

    wallet_instance->SetMinVersion(FEATURE_LATEST);
    wallet_instance->InitWalletFlags(wallet_creation_flags);

    if (!wallet_instance->IsWalletFlagSet(WALLET_FLAG_DESCRIPTORS)) {
        auto spk_man = wallet_instance->GetOrCreateLegacyScriptPubKeyMan();
        spk_man->SetupGeneration(false);
    } else {
        wallet_instance->SetupDescriptorScriptPubKeyMans();
    }

    tfm::format(std::cout, "Topping up keypool...\n");
    wallet_instance->TopUpKeyPool();
}

static std::shared_ptr<CWallet> MakeWallet(const std::string& name, const fs::path& path, DatabaseOptions options)
{
    DatabaseStatus status;
    bilingual_str error;
    std::unique_ptr<WalletDatabase> database = MakeDatabase(path, options, status, error);
    if (!database) {
        tfm::format(std::cerr, "%s\n", error.original);
        return nullptr;
    }

    // dummy chain interface
    std::shared_ptr<CWallet> wallet_instance{new CWallet(/*chain=*/nullptr, name, std::move(database)), WalletToolReleaseWallet};
    DBErrors load_wallet_ret;
    try {
        load_wallet_ret = wallet_instance->LoadWallet();
    } catch (const std::runtime_error&) {
        tfm::format(std::cerr, "Error loading %s. Is wallet being used by another process?\n", name);
        return nullptr;
    }

    if (load_wallet_ret != DBErrors::LOAD_OK) {
        if (load_wallet_ret == DBErrors::CORRUPT) {
            tfm::format(std::cerr, "Error loading %s: Wallet corrupted", name);
            return nullptr;
        } else if (load_wallet_ret == DBErrors::NONCRITICAL_ERROR) {
            tfm::format(std::cerr, "Error reading %s! All keys read correctly, but transaction data"
                            " or address book entries might be missing or incorrect.",
                name);
        } else if (load_wallet_ret == DBErrors::TOO_NEW) {
            tfm::format(std::cerr, "Error loading %s: Wallet requires newer version of %s",
                name, CLIENT_NAME);
            return nullptr;
        } else if (load_wallet_ret == DBErrors::NEED_REWRITE) {
            tfm::format(std::cerr, "Wallet needed to be rewritten: restart %s to complete", CLIENT_NAME);
            return nullptr;
        } else if (load_wallet_ret == DBErrors::NEED_RESCAN) {
            tfm::format(std::cerr, "Error reading %s! Some transaction data might be missing or"
                           " incorrect. Wallet requires a rescan.",
                name);
        } else {
            tfm::format(std::cerr, "Error loading %s", name);
            return nullptr;
        }
    }

    if (options.require_create) WalletCreate(wallet_instance.get(), options.create_flags);

    return wallet_instance;
}

static void WalletShowInfo(CWallet* wallet_instance)
{
    LOCK(wallet_instance->cs_wallet);

    tfm::format(std::cout, "Wallet info\n===========\n");
    tfm::format(std::cout, "Name: %s\n", wallet_instance->GetName());
    tfm::format(std::cout, "Format: %s\n", wallet_instance->GetDatabase().Format());
    tfm::format(std::cout, "Descriptors: %s\n", wallet_instance->IsWalletFlagSet(WALLET_FLAG_DESCRIPTORS) ? "yes" : "no");
    tfm::format(std::cout, "Encrypted: %s\n", wallet_instance->IsCrypted() ? "yes" : "no");
    tfm::format(std::cout, "HD (hd seed available): %s\n", wallet_instance->IsHDEnabled() ? "yes" : "no");
    tfm::format(std::cout, "Keypool Size: %u\n", wallet_instance->GetKeyPoolSize());
    tfm::format(std::cout, "Transactions: %zu\n", wallet_instance->mapWallet.size());
    tfm::format(std::cout, "Address Book: %zu\n", wallet_instance->m_address_book.size());
}

bool ExecuteWalletToolFunc(const ArgsManager& args, const std::string& command)
{
    if (args.IsArgSet("-format") && command != "createfromdump") {
        tfm::format(std::cerr, "The -format option can only be used with the \"createfromdump\" command.\n");
        return false;
    }
    if (args.IsArgSet("-dumpfile") && command != "dump" && command != "createfromdump") {
        tfm::format(std::cerr, "The -dumpfile option can only be used with the \"dump\" and \"createfromdump\" commands.\n");
        return false;
    }
    if (args.IsArgSet("-descriptors") && command != "create") {
        tfm::format(std::cerr, "The -descriptors option can only be used with the 'create' command.\n");
        return false;
    }
    if (args.IsArgSet("-legacy") && command != "create") {
        tfm::format(std::cerr, "The -legacy option can only be used with the 'create' command.\n");
        return false;
    }
    if (command == "create" && !args.IsArgSet("-wallet")) {
        tfm::format(std::cerr, "Wallet name must be provided when creating a new wallet.\n");
        return false;
    }
    const std::string name = args.GetArg("-wallet", "");
    const fs::path path = fsbridge::AbsPathJoin(GetWalletDir(), fs::PathFromString(name));

    if (command == "create") {
        DatabaseOptions options;
        ReadDatabaseArgs(args, options);
        options.require_create = true;
        // If -legacy is set, use it. Otherwise default to false.
        bool make_legacy = args.GetBoolArg("-legacy", false);
        // If neither -legacy nor -descriptors is set, default to true. If -descriptors is set, use its value.
        bool make_descriptors = (!args.IsArgSet("-descriptors") && !args.IsArgSet("-legacy")) || (args.IsArgSet("-descriptors") && args.GetBoolArg("-descriptors", true));
        if (make_legacy && make_descriptors) {
            tfm::format(std::cerr, "Only one of -legacy or -descriptors can be set to true, not both\n");
            return false;
        }
        if (!make_legacy && !make_descriptors) {
            tfm::format(std::cerr, "One of -legacy or -descriptors must be set to true (or omitted)\n");
            return false;
        }
        if (make_descriptors) {
            options.create_flags |= WALLET_FLAG_DESCRIPTORS;
            options.require_format = DatabaseFormat::SQLITE;
        }

        const std::shared_ptr<CWallet> wallet_instance = MakeWallet(name, path, options);
        if (wallet_instance) {
            WalletShowInfo(wallet_instance.get());
            wallet_instance->Close();
        }
    } else if (command == "info") {
        DatabaseOptions options;
        ReadDatabaseArgs(args, options);
        options.require_existing = true;
        const std::shared_ptr<CWallet> wallet_instance = MakeWallet(name, path, options);
        if (!wallet_instance) return false;
        WalletShowInfo(wallet_instance.get());
        wallet_instance->Close();
    } else if (command == "salvage") {
#ifdef USE_BDB
        bilingual_str error;
        std::vector<bilingual_str> warnings;
        bool ret = RecoverDatabaseFile(args, path, error, warnings);
        if (!ret) {
            for (const auto& warning : warnings) {
                tfm::format(std::cerr, "%s\n", warning.original);
            }
            if (!error.empty()) {
                tfm::format(std::cerr, "%s\n", error.original);
            }
        }
        return ret;
#else
        tfm::format(std::cerr, "Salvage command is not available as BDB support is not compiled");
        return false;
#endif
    } else if (command == "dump") {
        DatabaseOptions options;
        ReadDatabaseArgs(args, options);
        options.require_existing = true;
        DatabaseStatus status;

        if (args.GetBoolArg("-withinternalbdb", false) && IsBDBFile(BDBDataFile(path))) {
            options.require_format = DatabaseFormat::BERKELEY_RO;
        }

        bilingual_str error;
        std::unique_ptr<WalletDatabase> database = MakeDatabase(path, options, status, error);
        if (!database) {
            tfm::format(std::cerr, "%s\n", error.original);
            return false;
        }

        bool ret = DumpWallet(args, *database, error);
        if (!ret && !error.empty()) {
            tfm::format(std::cerr, "%s\n", error.original);
            return ret;
        }
        tfm::format(std::cout, "The dumpfile may contain private keys. To ensure the safety of your Bitcoin, do not share the dumpfile.\n");
        return ret;
    } else if (command == "createfromdump") {
        bilingual_str error;
        std::vector<bilingual_str> warnings;
        bool ret = CreateFromDump(args, name, path, error, warnings);
        for (const auto& warning : warnings) {
            tfm::format(std::cout, "%s\n", warning.original);
        }
        if (!ret && !error.empty()) {
            tfm::format(std::cerr, "%s\n", error.original);
        }
        return ret;
    } else if (command == "createfounder") {
        if (!args.IsArgSet("-wallet")) {
            tfm::format(std::cerr, "Wallet name must be provided when creating a new wallet.\n");
            return false;
        }
        DatabaseOptions options;
        ReadDatabaseArgs(args, options);
        options.require_create = true;
        options.create_flags |= WALLET_FLAG_DESCRIPTORS;
        options.require_format = DatabaseFormat::SQLITE;

        // Read the passphrase from the console (never from argv -> not in shell history),
        // with echo disabled, and confirm it (a typo here would lock the funds forever).
        // Done BEFORE creating the wallet, so a cancel/mismatch leaves no wallet on disk.
        SecureString pass1, pass2;
        if (!ReadPassphraseNoEcho("Enter a passphrase to encrypt the founder wallet: ", pass1) ||
            !ReadPassphraseNoEcho("Confirm passphrase: ", pass2)) {
            tfm::format(std::cerr, "Passphrase entry cancelled; aborting.\n");
            return false;
        }
        if (pass1.empty()) {
            tfm::format(std::cerr, "Empty passphrase; aborting.\n");
            return false;
        }
        if (pass1 != pass2) {
            tfm::format(std::cerr, "Passphrases do not match; aborting.\n");
            return false;
        }

        // MakeWallet with require_create REFUSES if the wallet already exists, so a
        // non-null instance here is always one we just created -> safe to delete on
        // failure, and existing wallets are never touched.
        const std::shared_ptr<CWallet> wallet_instance = MakeWallet(name, path, options);
        if (!wallet_instance) return false;

        // On any failure after creation: close and delete the just-created wallet, so
        // an unencrypted or half-set-up founder wallet can never be left usable.
        const auto fail = [&](const std::string& msg) -> bool {
            tfm::format(std::cerr, "%s\n", msg);
            wallet_instance->Close();
            try { fs::remove_all(path); } catch (const std::exception&) {}
            return false;
        };

        // Encrypt BEFORE deriving the address: encryption regenerates the HD seed,
        // so the printed address must come from the post-encryption descriptors.
        if (!wallet_instance->EncryptWallet(pass1)) {
            return fail("Failed to encrypt wallet; the unencrypted wallet has been removed.");
        }
        if (!wallet_instance->Unlock(pass1)) {
            return fail("Failed to unlock wallet after encryption; wallet removed.");
        }
        util::Result<CTxDestination> dest = wallet_instance->GetNewDestination(OutputType::BECH32, "founder");
        if (!dest) {
            return fail("Failed to derive the founder address; wallet removed: " + util::ErrorString(dest).original);
        }
        const std::string address = EncodeDestination(*dest);

        // Fully lock, flush and close the wallet BEFORE declaring success, so success
        // is reported only once the encrypted wallet is safely persisted.
        wallet_instance->Lock();
        wallet_instance->Close();

        tfm::format(std::cout, "Founder wallet created and ENCRYPTED (descriptors, SQLite).\n");
        tfm::format(std::cout, "Founder receive address: %s\n", address);
        tfm::format(std::cout, "Back up the wallet file now (it is encrypted). Give out ONLY this address.\n");
    } else {
        tfm::format(std::cerr, "Invalid command: %s\n", command);
        return false;
    }

    return true;
}
} // namespace WalletTool
} // namespace wallet
