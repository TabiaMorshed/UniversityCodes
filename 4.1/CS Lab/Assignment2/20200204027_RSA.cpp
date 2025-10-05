#include <iostream>
using namespace std;

long int p, q, n, phi, e, d;
// Checking if a number is prime
bool prime(long int num)
{
    for (long int i = 2; i * i <= num; i++)
    {
        if (num % i == 0)
        {
            return false;
        }
    }
    return true;
}

// Calculating private exponent d
long int calculateD(long int e)
{
    long int k = 1;
    while (true)
    {
        k += phi;
        if (k % e == 0)
        {
            return (k / e);
        }
    }
}

// Calculating public exponent e and private exponent d
void calculateE()
{
    for (long int j = 2; j < phi; j++)
    {
        if (phi % j == 0)
        {
            continue;
        }
        if (prime(j) && j != p && j != q)
        {
            e = j;
            d = calculateD(e);
            break;
        }
    }
}

int main()
{
    cout << "Enter the value of p: ";
    cin >> p;
    if (!prime(p))
    {
        cout << "p is not a prime number\n";
        exit(1);
    }

    cout << "Enter the value of q: ";
    cin >> q;
    if (!prime(q))
    {
        cout << "q is not a prime number\n";
        exit(1);
    }

    n = p * q;
    phi = (p - 1) * (q - 1);
    calculateE();

    cout << "Enter the Message (Plaintext): ";
    char message[100];
    cin.ignore(); // Ignoring newline character left in the stream from previous input
    cin.getline(message, sizeof(message));

    cout << "n =" << n << endl;
    cout << "phi =" << phi << endl;
    cout << "e = " << e << endl;
    cout << "d = " << d << endl;

    char enmessage[100] = {0};
    char demessage[100] = {0};

    // Encrypting each character in the message using RSA algorithm
    for (int i = 0; message[i] != '\0'; i++)
    {
        int m = message[i]; // Converting character to integer representation

        long int c = 1;

        for (int j = 0; j < e; j++)
        {
            c = (c * m) % n;
        }
        enmessage[i] = c;

        int k = 1;
        // Decrypting character using private exponent d
        for (int j = 0; j < d; j++)
        {
            k = (k * c) % n;
        }
        demessage[i] = k;
    }

    cout << "The Encrypted message is: ";
    for (int i = 0; enmessage[i] != 0; i++)
    {
        cout << enmessage[i] << " ";
    }
    cout << "\nThe Decrypted Message is: ";

    for (int i = 0; demessage[i] != 0; i++)
    {
        cout << demessage[i];
    }

    cout << endl;
    return 0;
}
