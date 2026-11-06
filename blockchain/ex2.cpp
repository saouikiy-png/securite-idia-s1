
#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <iomanip>
#include <chrono>
#include <cstdint>
#include <openssl/sha.h>

using namespace std;
using namespace chrono;

// ==================================================
// Fonction SHA-256 : identique dans son principe a ex1
// ==================================================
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

// ==================================================
// Classe Block
// ==================================================
class Block {
public:
    int index;
    string data;
    string previousHash;
    string hash;
    uint64_t nonce;
    int difficulty;

    Block(int idx, const string& blockData,
          const string& prevHash, int diff)
        : index(idx),
          data(blockData),
          previousHash(prevHash),
          nonce(0),
          difficulty(diff) {
        hash = calculateHash();
    }

    // Calculer le hash du bloc
    string calculateHash() const {
        string input =
            to_string(index) + "|" +
            data + "|" +
            previousHash + "|" +
            to_string(nonce) + "|" +
            to_string(difficulty);

        return sha256(input);
    }

    // Verifier si le hash respecte la difficulte
    bool hasValidProof() const {
        if (difficulty < 0 || difficulty > 64) {
            return false;
        }

        return hash.substr(0, difficulty) ==
               string(difficulty, '0');
    }

    // Miner le bloc en recherchant un nonce valide
    uint64_t mineBlock() {
        auto start = steady_clock::now();
        uint64_t attempts = 0;

        do {
            hash = calculateHash();
            attempts++;

            if (hasValidProof()) {
                break;
            }

            nonce++;
        } while (true);

        auto end = steady_clock::now();

        double elapsed =
            duration<double, milli>(end - start).count();

        cout << "Bloc " << index
             << " mine avec succes !" << endl;
        cout << "Difficulte : " << difficulty << endl;
        cout << "Nonce : " << nonce << endl;
        cout << "Tentatives : " << attempts << endl;
        cout << "Hash : " << hash << endl;
        cout << "Temps : " << fixed << setprecision(3)
             << elapsed << " ms" << endl << endl;

        return attempts;
    }
};

// ==================================================
// Classe Blockchain
// ==================================================
class Blockchain {
private:
    vector<Block> chain;

public:
    // Creer le bloc genesis
    Blockchain() {
        Block genesis(0, "Genesis Block", "0", 2);
        genesis.mineBlock();
        chain.push_back(genesis);
    }

    // Ajouter un bloc a la chaine
    void addBlock(const string& data, int difficulty) {
        if (difficulty < 0 || difficulty > 64) {
            cout << "Difficulte invalide !" << endl;
            return;
        }

        const Block& previous = chain.back();

        Block newBlock(
            static_cast<int>(chain.size()),
            data,
            previous.hash,
            difficulty
        );

        newBlock.mineBlock();
        chain.push_back(newBlock);
    }

    // Verifier l'integrite de la chaine
    bool isChainValid() const {
        for (size_t i = 0; i < chain.size(); i++) {
            const Block& current = chain[i];

            // Verifier le hash du bloc
            if (current.hash != current.calculateHash()) {
                return false;
            }

            // Verifier la preuve de travail
            if (!current.hasValidProof()) {
                return false;
            }

            // Verifier le lien avec le bloc precedent
            if (i > 0 &&
                current.previousHash != chain[i - 1].hash) {
                return false;
            }
        }

        return true;
    }

    // Afficher les blocs de la chaine
    void displayChain() const {
        cout << "\n===== CONTENU DE LA BLOCKCHAIN ====="
             << endl;

        for (const Block& block : chain) {
            cout << "\nIndex : " << block.index << endl;
            cout << "Donnees : " << block.data << endl;
            cout << "Hash precedent : "
                 << block.previousHash << endl;
            cout << "Nonce : " << block.nonce << endl;
            cout << "Difficulte : "
                 << block.difficulty << endl;
            cout << "Hash : " << block.hash << endl;
        }
    }
};

// ==================================================
// Programme principal
// ==================================================
int main() {
    cout << "===== EXERCICE 2 : PROOF OF WORK ====="
         << endl << endl;

    // Partie 1 : comparer les difficultes
    cout << "===== COMPARAISON DES DIFFICULTES ====="
         << endl << endl;

    for (int difficulty = 1; difficulty <= 5;
         difficulty++) {

        Block testBlock(
            0,
            "Test Proof of Work",
            "0",
            difficulty
        );

        cout << "--- Test difficulte "
             << difficulty << " ---" << endl;

        testBlock.mineBlock();
    }

    // Partie 2 : construire une blockchain
    cout << "\n===== CONSTRUCTION DE LA BLOCKCHAIN ====="
         << endl << endl;

    Blockchain blockchain;

    blockchain.addBlock("Transaction A -> B", 3);
    blockchain.addBlock("Transaction B -> C", 3);

    blockchain.displayChain();

    // Partie 3 : verifier l'integrite
    cout << "\n===== VERIFICATION DE LA CHAINE ====="
         << endl;

    if (blockchain.isChainValid()) {
        cout << "Blockchain validee : integrite OK."
             << endl;
    } else {
        cout << "Erreur : blockchain invalide !"
             << endl;
    }

    return 0;
}
