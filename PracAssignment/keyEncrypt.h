#ifndef KEYENCRYPT_H
#define KEYENCRYPT_H

using namespace std;

class KeyEncrypt {
public:
	
	bitset<8> key1, key2;
	
	KeyEncrypt(bitset<10> key) 
	: encrypt()
	{ 
		cout << "\n ---- generating keys from bit set: " << key << " ----\n\n";
		
		// IMPORTANT: "generateKey1()" passes key by reference. This is so that "generateKey2()" can pickup
		// 			  where the "generateKey1()" (I.e. access the value of key prior to the 1st p8() call)
		generateKey1(key);
		generateKey2(key);
	}

	void generateKey1(bitset<10>&);
	void generateKey2(bitset<10>);

private:
	EncryptFunctions encrypt;
	
};

void KeyEncrypt::generateKey1(bitset<10>& key) {
	
	/*
	*	---- declaring of some variables ----
	*/
	
	array<bitset<5>, 2> splitSets;
	bitset<5> leftSet, rightSet;
	
	/*
	*	---- actual generating of key 1 ----
	*/
	
	key = encrypt.permutate10(key);
	
	splitSets = encrypt.splitSet10(key);
	leftSet = splitSets[0];
	rightSet = splitSets[1];
	
	leftSet = encrypt.leftShiftKey(1, leftSet);
	rightSet = encrypt.leftShiftKey(1, rightSet);
 
	key = encrypt.joinSet10(leftSet, rightSet);	// re-assign call by reference key for access in "generateKey2()"
	
	key1 = encrypt.permutate8(key);
	
	cout << "\nGenerated Key 1:\n" << key1 << "\n\n";
}

void KeyEncrypt::generateKey2(bitset<10> key) {

	/*
	*	---- declaring of some variables ----
	*/
	
	array<bitset<5>, 2> splitSets;
	bitset<5> leftSet, rightSet;
	
	/*
	*	---- actual generating of key 2 ----
	*/
	
	splitSets = encrypt.splitSet10(key);
	leftSet = splitSets[0];
	rightSet = splitSets[1];
	
	leftSet = encrypt.leftShiftKey(2, leftSet);
	rightSet = encrypt.leftShiftKey(2, rightSet);
	
	key = encrypt.joinSet10(leftSet, rightSet);
	
	key2 = encrypt.permutate8(key);
	
	cout << "\nGenerated Key 2:\n" << key2 << "\n\n";
}

#endif // KEYENCRYPT_H