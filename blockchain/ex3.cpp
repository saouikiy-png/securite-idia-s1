
#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <iomanip>
#include <chrono>
#include <random>
#include <cstdint>
#include <openssl/sha.h>

using namespace std;
using namespace chrono;

// Calcul du hash SHA-256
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

// ==================== PROOF OF WORK ====================

struct PoWResult {
    string hash;
    uint64_t nonce;
    uint64_t attempts;
    double timeMs;
};

PoWResult proofOfWork(
    const string& blockData,
    int difficulty
) {
    if (difficulty < 1 || difficulty > 64) {
        throw invalid_argument("Difficulte invalide");
    }

    uint64_t nonce = 0;
    uint64_t attempts = 0;
    string hash;

    const string target(difficulty, '0');

    auto start = steady_clock::now();

    while (true) {
        string input = blockData + "|" + to_string(nonce);
        hash = sha256(input);
        attempts++;

        if (hash.substr(0, difficulty) == target) {
            break;
        }

        if (nonce == UINT64_MAX) {
            throw runtime_error("Nonce maximal atteint");
        }

        nonce++;
    }

    auto end = steady_clock::now();

    double elapsed =
        duration<double, milli>(end - start).count();

    return {hash, nonce, attempts, elapsed};
}

// ==================== PROOF OF STAKE ====================

struct Validator {
    string name;
    uint64_t stake;
};

struct PoSResult {
    string validator;
    string hash;
    uint64_t totalStake;
    double timeMs;
};

PoSResult proofOfStake(
    const string& blockData,
    const vector<Validator>& validators,
    mt19937_64& generator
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

    auto start = steady_clock::now();

    // Tirage pondere selon les mises
    uniform_int_distribution<uint64_t> distribution(
        1, totalStake
    );

    uint64_t ticket = distribution(generator);
    uint64_t cumulativeStake = 0;
    string selectedValidator;

    for (const Validator& v : validators) {
        cumulativeStake += v.stake;

        if (ticket <= cumulativeStake) {
            selectedValidator = v.name;
            break;
        }
    }

    // Simulation de la validation du bloc
    string hash = sha256(
        blockData + "|" + selectedValidator
    );

    auto end = steady_clock::now();

    double elapsed =
        duration<double, milli>(end - start).count();

    return {
        selectedValidator,
        hash,
        totalStake,
        elapsed
    };
}

// ==================== PROGRAMME PRINCIPAL ====================

int main() {
    try {
        const string blockData =
            "Bloc 1 | Transaction A -> B";

        cout << "===== EXERCICE 3 : PROOF OF STAKE ====="
             << endl;

        // Test du Proof of Work
        cout << "\n--- PROOF OF WORK ---" << endl;

        int difficulty = 4;

        PoWResult powResult =
            proofOfWork(blockData, difficulty);

        cout << "Difficulte : " << difficulty << endl;
        cout << "Nonce : " << powResult.nonce << endl;
        cout << "Tentatives : " << powResult.attempts
             << endl;
        cout << "Hash : " << powResult.hash << endl;
        cout << "Temps : " << fixed << setprecision(3)
             << powResult.timeMs << " ms" << endl;

        // Liste des validateurs
        vector<Validator> validators = {
            {"Validateur A", 50},
            {"Validateur B", 30},
            {"Validateur C", 20}
        };

        // Initialiser le generateur avant la mesure
        mt19937_64 generator(12345);

        cout << "\n--- PROOF OF STAKE ---" << endl;

        PoSResult posResult =
            proofOfStake(blockData, validators, generator);

        cout << "Mise totale : "
             << posResult.totalStake << endl;
        cout << "Validateur selectionne : "
             << posResult.validator << endl;
        cout << "Hash du bloc : "
             << posResult.hash << endl;
        cout << "Temps : " << fixed << setprecision(3)
             << posResult.timeMs << " ms" << endl;

        // Comparaison des temps
        cout << "\n--- COMPARAISON ---" << endl;

        cout << "Temps PoW : "
             << powResult.timeMs << " ms" << endl;
        cout << "Temps PoS : "
             << posResult.timeMs << " ms" << endl;

        if (powResult.timeMs < posResult.timeMs) {
            cout << "PoW est plus rapide sur cette execution."
                 << endl;
        } else if (posResult.timeMs < powResult.timeMs) {
            cout << "PoS est plus rapide sur cette execution."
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
