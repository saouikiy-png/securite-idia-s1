
#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <iomanip>
#include <chrono>
#include <cstdint>
#include <stdexcept>
#include <openssl/sha.h>

using namespace std;
using namespace chrono;

// ==================== SHA-256 ====================

string sha256(const string& data) {
    unsigned char hash[SHA256_DIGEST_LENGTH];

    SHA256(
        reinterpret_cast<const unsigned char*>(data.data()),
        data.size(),
        hash
    );

    stringstream ss;

    for (int i = 0; i < SHA256_DIGEST_LENGTH; i++) {
        ss << hex << setw(2) << setfill('0')
           << static_cast<int>(hash[i]);
    }

    return ss.str();
}

// ==================== VALIDATEURS PoS ====================

struct Validator {
    string name;
    uint64_t stake;
};

// Selection deterministe et ponderee pour la simulation PoS
string selectValidator(
    int index,
    const string& previousHash,
    const vector<string>& transactions,
    const vector<Validator>& validators
) {
    if (validators.empty()) {
        throw invalid_argument("Aucun validateur");
    }

    uint64_t totalStake = 0;

    for (const Validator& v : validators) {
        if (v.stake == 0 ||
            v.stake > UINT64_MAX - totalStake) {
            throw invalid_argument("Mise invalide");
        }

        totalStake += v.stake;
    }

    string seed = to_string(index) + "|" + previousHash;

    for (const string& tx : transactions) {
        seed += "|" + tx;
    }

    string selectionHash = sha256("POS|" + seed);

    uint64_t value = stoull(selectionHash.substr(0, 16), nullptr, 16);
    uint64_t ticket = value % totalStake + 1;

    uint64_t cumulative = 0;

    for (const Validator& v : validators) {
        cumulative += v.stake;

        if (ticket <= cumulative) {
            return v.name;
        }
    }

    return validators.back().name;
}

// ==================== BLOC ====================

class Block {
public:
    int index;
    vector<string> transactions;
    string previousHash;
    string hash;
    uint64_t nonce;
    int difficulty;
    string consensus;
    string validator;

    Block(
        int idx,
        const vector<string>& txs,
        const string& prevHash,
        const string& method,
        int diff
    ) : index(idx),
        transactions(txs),
        previousHash(prevHash),
        nonce(0),
        difficulty(diff),
        consensus(method),
        validator("Aucun") {
        hash = calculateHash();
    }

    // Construire les donnees a hacher
    string calculateHash() const {
        string input =
            to_string(index) + "|" +
            previousHash + "|" +
            to_string(nonce) + "|" +
            to_string(difficulty) + "|" +
            consensus + "|" +
            validator;

        for (const string& tx : transactions) {
            input += "|" + to_string(tx.size()) + ":" + tx;
        }

        return sha256(input);
    }

    // Preuve de travail
    void minePoW() {
        if (difficulty < 1 || difficulty > 64) {
            throw invalid_argument("Difficulte PoW invalide");
        }

        const string target(difficulty, '0');

        nonce = 0;

        do {
            hash = calculateHash();

            if (hash.substr(0, difficulty) == target) {
                break;
            }

            if (nonce == UINT64_MAX) {
                throw runtime_error("Nonce maximal atteint");
            }

            nonce++;
        } while (true);
    }

    // Validation simulee par Proof of Stake
    void validatePoS(const vector<Validator>& validators) {
        nonce = 0;

        validator = selectValidator(
            index, previousHash, transactions, validators
        );

        hash = calculateHash();
    }

    // Verifier la preuve propre au bloc
    bool hasValidConsensus(
        const vector<Validator>& validators
    ) const {
        if (consensus == "PoW") {
            if (difficulty < 1 || difficulty > 64) {
                return false;
            }

            return hash.substr(0, difficulty) ==
                   string(difficulty, '0');
        }

        if (consensus == "PoS") {
            if (validator == "Aucun") {
                return false;
            }

            return validator == selectValidator(
                index, previousHash, transactions, validators
            );
        }

        return false;
    }
};

// ==================== BLOCKCHAIN ====================

class Blockchain {
private:
    vector<Block> chain;
    string consensus;
    int difficulty;
    vector<Validator> validators;

public:
    Blockchain(
        const string& method,
        int diff,
        const vector<Validator>& validatorList
    ) : consensus(method),
        difficulty(diff),
        validators(validatorList) {

        if (consensus != "PoW" && consensus != "PoS") {
            throw invalid_argument("Consensus inconnu");
        }

        if (consensus == "PoW" &&
            (difficulty < 1 || difficulty > 64)) {
            throw invalid_argument("Difficulte invalide");
        }

        Block genesis(
            0, {"Genesis Block"}, "0", consensus, difficulty
        );

        if (consensus == "PoW") {
            genesis.minePoW();
        } else {
            genesis.validatePoS(validators);
        }

        chain.push_back(genesis);
    }

    // Ajouter un bloc contenant plusieurs transactions
    void addBlock(const vector<string>& transactions) {
        const Block& previous = chain.back();

        Block newBlock(
            static_cast<int>(chain.size()),
            transactions,
            previous.hash,
            consensus,
            difficulty
        );

        auto start = steady_clock::now();

        if (consensus == "PoW") {
            newBlock.minePoW();
        } else {
            newBlock.validatePoS(validators);
        }

        auto end = steady_clock::now();

        double elapsed =
            duration<double, milli>(end - start).count();

        cout << "Bloc " << newBlock.index
             << " ajoute avec " << consensus << endl;
        cout << "Hash : " << newBlock.hash << endl;

        if (consensus == "PoW") {
            cout << "Nonce : " << newBlock.nonce << endl;
        } else {
            cout << "Validateur : " << newBlock.validator << endl;
        }

        cout << "Temps de validation : "
             << fixed << setprecision(3)
             << elapsed << " ms" << endl << endl;

        chain.push_back(newBlock);
    }

    // Verifier l'integrite de toute la chaine
    bool isValid() const {
        for (size_t i = 0; i < chain.size(); i++) {
            const Block& current = chain[i];

            // Le hash doit correspondre aux donnees actuelles
            if (current.hash != current.calculateHash()) {
                return false;
            }

            // Le consensus du bloc doit etre valide
            if (!current.hasValidConsensus(validators)) {
                return false;
            }

            // Le lien vers le bloc precedent doit etre correct
            if (i == 0) {
                if (current.previousHash != "0") {
                    return false;
                }
            } else {
                if (current.previousHash != chain[i - 1].hash) {
                    return false;
                }
            }
        }

        return true;
    }

    // Afficher la blockchain
    void display() const {
        cout << "\n===== BLOCKCHAIN " << consensus
             << " =====" << endl;

        for (const Block& block : chain) {
            cout << "\nIndex : " << block.index << endl;
            cout << "Consensus : " << block.consensus << endl;
            cout << "Transactions :" << endl;

            for (const string& tx : block.transactions) {
                cout << "  - " << tx << endl;
            }

            cout << "Hash precedent : "
                 << block.previousHash << endl;
            cout << "Hash courant : " << block.hash << endl;

            if (block.consensus == "PoW") {
                cout << "Nonce : " << block.nonce << endl;
                cout << "Difficulte : "
                     << block.difficulty << endl;
            } else {
                cout << "Validateur : "
                     << block.validator << endl;
            }
        }
    }

    // Modifier volontairement une transaction
    void tamperTransaction(
        size_t blockIndex,
        size_t transactionIndex,
        const string& newValue
    ) {
        if (blockIndex >= chain.size() ||
            transactionIndex >= chain[blockIndex].transactions.size()) {
            throw out_of_range("Bloc ou transaction introuvable");
        }

        chain[blockIndex].transactions[transactionIndex] = newValue;

        // Ne pas recalculer les hashes :
        // le test doit detecter la falsification.
    }
};

// ==================== PROGRAMME PRINCIPAL ====================

int main() {
    try {
        vector<Validator> validators = {
            {"Validateur A", 50},
            {"Validateur B", 30},
            {"Validateur C", 20}
        };

        cout << "===== EXERCICE 4 : BLOCKCHAIN FROM SCRATCH ====="
             << endl;

        // ---------- Blockchain PoW ----------
        auto startPoW = steady_clock::now();

        Blockchain powChain("PoW", 4, validators);

        powChain.addBlock({
            "Alice -> Bob : 10",
            "Bob -> Claire : 3"
        });

        powChain.addBlock({
            "Claire -> David : 2",
            "David -> Alice : 1"
        });

        auto endPoW = steady_clock::now();

        double timePoW =
            duration<double, milli>(endPoW - startPoW).count();

        powChain.display();

        cout << "\nIntegrite PoW : "
             << (powChain.isValid() ? "VALIDE" : "INVALIDE")
             << endl;

        // ---------- Blockchain PoS ----------
        auto startPoS = steady_clock::now();

        Blockchain posChain("PoS", 0, validators);

        posChain.addBlock({
            "Alice -> Bob : 10",
            "Bob -> Claire : 3"
        });

        posChain.addBlock({
            "Claire -> David : 2",
            "David -> Alice : 1"
        });

        auto endPoS = steady_clock::now();

        double timePoS =
            duration<double, milli>(endPoS - startPoS).count();

        posChain.display();

        cout << "\nIntegrite PoS : "
             << (posChain.isValid() ? "VALIDE" : "INVALIDE")
             << endl;

        // ---------- Test de falsification ----------
        cout << "\n===== TEST DE MODIFICATION =====" << endl;

        powChain.tamperTransaction(
            1, 0, "Alice -> Bob : 1000"
        );

        cout << "Apres modification d'une transaction PoW : "
             << (powChain.isValid() ? "VALIDE" : "MODIFICATION DETECTEE")
             << endl;

        posChain.tamperTransaction(
            1, 0, "Alice -> Bob : 1000"
        );

        cout << "Apres modification d'une transaction PoS : "
             << (posChain.isValid() ? "VALIDE" : "MODIFICATION DETECTEE")
             << endl;

        // ---------- Comparaison ----------
        cout << "\n===== COMPARAISON DES TEMPS =====" << endl;

        cout << "Construction PoW : "
             << fixed << setprecision(3)
             << timePoW << " ms" << endl;

        cout << "Construction PoS : "
             << timePoS << " ms" << endl;

        if (timePoW < timePoS) {
            cout << "PoW plus rapide lors de cette execution."
                 << endl;
        } else if (timePoS < timePoW) {
            cout << "PoS plus rapide lors de cette execution."
                 << endl;
        } else {
            cout << "Temps identiques a la precision mesuree."
                 << endl;
        }

    } catch (const exception& e) {
        cerr << "Erreur : " << e.what() << endl;
        return 1;
    }

    return 0;
}
