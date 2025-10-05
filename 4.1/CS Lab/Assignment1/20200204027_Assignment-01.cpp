#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

int main() {
    std::string plaintext;
    std::string key;

    std::cout << "Enter the plaintext to encrypt: ";
    std::getline(std::cin, plaintext);
    std::cout << "Enter the key: ";
    std::getline(std::cin, key);

    key.erase(std::remove(key.begin(), key.end(), ' '), key.end());
    plaintext.erase(std::remove(plaintext.begin(), plaintext.end(), ' '), plaintext.end());
    std::transform(key.begin(), key.end(), key.begin(), ::toupper);
    std::transform(plaintext.begin(), plaintext.end(), plaintext.begin(), ::toupper);


    int keyLen = key.length();
    int plaintextLen = plaintext.length();
    int rowNumber = (plaintextLen + keyLen - 1) / keyLen;
    std::vector<std::vector<char>> block(rowNumber, std::vector<char>(keyLen, 'X'));
    int k = 0;
    for (int i = 0; i < rowNumber; i++) {
        for (int j = 0; j < keyLen; j++) {
            if (k < plaintextLen)
                block[i][j] = plaintext[k++];
        }
    }


    int order[keyLen];
    for (int i = 0; i < keyLen; i++)
        order[i] = key[i] - 'A';
    int indexOrder[keyLen];
    for (int i = 0; i < keyLen; i++)
        indexOrder[i] = i;
    for (int i = 0; i < keyLen - 1; i++) {
        for (int j = i + 1; j < keyLen; j++) {
            if (order[i] > order[j]) {
                int temp = order[i];
                order[i] = order[j];
                order[j] = temp;
                temp = indexOrder[i];
                indexOrder[i] = indexOrder[j];
                indexOrder[j] = temp;
            }
        }
    }


    std::cout << "\nBlock:" << std::endl;
    for (auto i : block) {
        for (auto j : i) {
            std::cout << j << " ";
        }
        std::cout << std::endl;
    }


    std::cout << "\nEncrypted message: ";
    for (int i = 0; i < keyLen; i++) {
        for (int j = 0; j < rowNumber; j++) {
            std::cout << block[j][indexOrder[i]] << " ";
        }
    }
    return 0;
}
