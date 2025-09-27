// standard libaries
#include <iostream>
#include <bitset>
#include <array>
#include <cstring>

// header files
#include "encryptFuncs.h"
#include "keyEncrypt.h"
#include "plainEncrypt.h"

using namespace std;

bool checkArgs(int, char**);
bool chooseEncrypt();

int main(int argc, char* argv[]) {

	// basic error checking of cmd line args
	if (!checkArgs(argc, argv)) {
		cout << "\nExpected: ./s_des <8-bit text> <10-bit key>\n\n";
		return 0;
	}
	
	// extracting of cmd line args
	bitset<8> plainText(argv[1]);
	
	bitset<10> inputKey(argv[2]);
	
	bool willEncrypt = chooseEncrypt();

	// generating of keys (handled in KeyEncrypt constuctor)
	KeyEncrypt key(inputKey);
	
	// encryption/decryption of plain text via keys
	PlaintextEncrypt encrypt(plainText, key.key1, key.key2, willEncrypt);

    return 0;
}

bool checkArgs(int argc, char** argv) {
	
	if (argc != 3) {
		return false;
	}
	
	if (strlen(argv[1]) != 8 ) {
		return false;
	}
	
	if (strlen(argv[2]) != 10) {
		return false;
	}
	
	return true;
}

bool chooseEncrypt() {
	
	char ans;
	cout << "\nTo choose Encryption, enter \"E\";\nTo choose Decryption, enter \"D\":\n";
	
	while (1) {
		
		cin >> ans;
		if (ans == 'D' || ans == 'E') {
			break;
		}

		cout << "Invalid selection, please try again...\n";
	}
	
	if (ans == 'E') {
		
		cout << "Encryption Chosen\n";
		return true;
	}
	
	cout << "Decryption Chosen\n";
	return false;
}
