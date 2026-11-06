
#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include <sstream>
#include <openssl/sha.h>

using namespace std;

// Calcul du hash SHA-256
string sha256(const string& data) {
    unsigned char hash[SHA256_DIGEST_LENGTH];

    SHA256(
        reinterpret_cast<const unsigned char*>(data.c_str()),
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

// Construction de la racine de Merkle
string merkleRoot(const vector<string>& transactions) {
    if (transactions.empty()) {
        return "";
    }

    vector<string> level;

    // Hacher chaque transaction
    for (const string& transaction : transactions) {
        level.push_back(sha256(transaction));
    }

    // Construire les niveaux successifs
    while (level.size() > 1) {
        vector<string> nextLevel;

        for (size_t i = 0; i < level.size(); i += 2) {
            string left = level[i];
            string right;

            if (i + 1 < level.size()) {
                right = level[i + 1];
            } else {
                right = left;
            }

            nextLevel.push_back(sha256(left + right));
        }

        level = nextLevel;
    }

    return level[0];
}

int main() {
    vector<string> transactions = {
        "Transaction A",
        "Transaction B",
        "Transaction C",
        "Transaction D"
    };

    cout << "=== ARBRE DE MERKLE SHA-256 ===\n";
    cout << "Nombre de transactions : "
         << transactions.size() << "\n\n";

    for (const string& transaction : transactions) {
        cout << transaction << " -> "
             << sha256(transaction) << "\n";
    }

    cout << "\nRacine de Merkle : "
         << merkleRoot(transactions) << "\n";

    return 0;
}
