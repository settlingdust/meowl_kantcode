#include <iostream>
#include <cmath>
#include <bitset>
using namespace std;

bool isPrime(int n) {
    if (n <= 1) return false;
    if (n == 2) return true;
    if (n % 2 == 0) return false;
    int lim = (int)sqrt(n);
    for (int i = 3; i <= lim; i += 2)
        if (n % i == 0) return false;
    return true;
}

void unpack(int n) {
    if (n < 0) n = -n;
    if (n == 0) { cout << "0\n"; return; }
    while (n > 0) {
        cout << n % 10 << " ";
        n /= 10;
    }
    cout << "\n";
}

void printBitset(int n) {
    bitset<32> b(n);
    cout << b << "\n";
}

void printManual(int n) {
    unsigned u = (unsigned)n;
    for (int i = 31; i >= 0; --i)
        cout << ((u >> i) & 1u);
    cout << "\n";
}

int main() {
    int v = 9;

    cout << isPrime(9) << " " << isPrime(7) << "\n";
    unpack(123);
    printBitset(v);
    printManual(v);

    auto lambdaCount = [](int x) -> int {
        unsigned u = (unsigned)x;
        int c = 0;
        while (u) { c += (u & 1u); u >>= 1; }
        return c;
    };

    int (*fp)(int) = lambdaCount;
    cout << "ones=" << fp(9) << " bitset=" << bitset<32>(9).count() << "\n";
    return 0;
}