#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
#include <sstream>

using namespace std;

// Функція циклічного зсуву вліво  [cite: 169, 185]
uint32_t leftRotate(uint32_t value, int bits) {
    return (value << bits) | (value >> (32 - bits));
}

// Реалізація алгоритму геш-функції SHA-1 [cite: 173]
string getSHA1Hash(string message) {
    // 1. Ініціалізація п'яти 32-бітних змінних  [cite: 175, 179]
    uint32_t h0 = 0x67452301;
    uint32_t h1 = 0xEFCDAB89;
    uint32_t h2 = 0x98BADCFE;
    uint32_t h3 = 0x10325476;
    uint32_t h4 = 0xC3D2E1F0;

    // Підготовка даних  [cite: 181, 183]
    uint32_t w[80] = { 0 };
    for (size_t i = 0; i < message.length() && i < 16; i++) {
        w[i] = (uint32_t)message[i] << 24;
    }

    // Розширення масиву слів [cite: 184, 185]
    for (int i = 16; i < 80; i++) {
        w[i] = leftRotate((w[i - 3] ^ w[i - 8] ^ w[i - 14] ^ w[i - 16]), 1);
    }

    // Ініціалізація локальних змінних [cite: 186, 190]
    uint32_t a = h0, b = h1, c = h2, d = h3, e = h4;

    // Основний цикл обробки  [cite: 191]
    for (int i = 0; i < 80; i++) {
        uint32_t f, k;
        if (i <= 19) {
            f = (b & c) | ((~b) & d); // [cite: 193]
            k = 0x5A827999;           // [cite: 194]
        }
        else if (i <= 39) {
            f = b ^ c ^ d;            // [cite: 196]
            k = 0x6ED9EBA1;           // [cite: 197]
        }
        else if (i <= 59) {
            f = (b & c) | (b & d) | (c & d); // [cite: 199]
            k = 0x8F1BBCDC;                  // [cite: 200]
        }
        else {
            f = b ^ c ^ d;            // [cite: 202]
            k = 0xCA62C1D6;           // [cite: 203]
        }

        uint32_t temp = leftRotate(a, 5) + f + e + k + w[i]; // [cite: 204]
        e = d; // [cite: 205]
        d = c; // [cite: 206]
        c = leftRotate(b, 30); // [cite: 207]
        b = a; // [cite: 208]
        a = temp; // [cite: 209]
    }

    // Обчислення підсумкового значення гешу [cite: 211, 215]
    stringstream ss;
    ss << hex << setfill('0') << setw(8) << (h0 + a)
        << setw(8) << (h1 + b)
        << setw(8) << (h2 + c)
        << setw(8) << (h3 + d)
        << setw(8) << (h4 + e);

    return ss.str(); // [cite: 216]
}

int main() {
    string input;
    cout << "Enter massage (SHA-1): ";
    getline(cin, input);

    string result = getSHA1Hash(input);
    cout << "Result: " << result << endl;

    cout << "\nPress enter to exit";
    cin.get();
    return 0;
}