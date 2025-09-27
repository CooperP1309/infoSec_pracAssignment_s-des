#ifndef PLAINENCRYPT_H
#define PLAINENCRYPT_H

using namespace std;

class PlaintextEncrypt {
public:
   
   PlaintextEncrypt(bitset<8> plainText, bitset<8> passedKey1, bitset<8> passedKey2, bool willEncrypt)
   : encrypt() 
   {	
		/*
		*	---- declaring of some variables ----
		*/
	
		array<bitset<4>, 2> splitSets;
		bitset<4> leftSet, rightSet;
		keyArray[0] = passedKey1;
		keyArray[1] = passedKey2;
		key1Used = !willEncrypt;				// bool decides which key to use in "functKey()"
	
		/*
		*	---- actual encrypting of plain text ----
		*/
	
		cout << "\n ---- Encrypting plain text: " << plainText << "----\n\n"; 
	
		plainText = encrypt.permutateInit(plainText);
	
		splitSets = encrypt.splitSet8(plainText);
		leftSet = splitSets[0];
		rightSet = splitSets[1];
	
		functKey(leftSet, rightSet);
		key1Used = !key1Used;
		
		encrypt.switchBitSets(leftSet, rightSet);
		
		functKey(leftSet, rightSet);
		
		encryptedText = encrypt.joinSet8(leftSet, rightSet);
		encryptedText = encrypt.permutateInitInverse(encryptedText);
		
		if (willEncrypt) {
			cout << "\nEncrypted Text:\n";
		}
		else {
			cout << "\nDecrypted Text:\n";
		}
		
		cout << encryptedText << "\n\n";
   }

private:
	EncryptFunctions encrypt;
	array<bitset<8>, 2> keyArray;
	bool key1Used;
	bitset<8> encryptedText;
	
	void functKey(bitset<4>&, bitset<4>&);
};

void PlaintextEncrypt::functKey(bitset<4>& leftSet, bitset<4>& rightSet) {
	
	/*
	*	---- declaring of some variables ----
	*/
	
	array<bitset<4>, 2> splitSets;	// will hold POST xor sets
	
	/*
	*	---- actual application of Funct Key
	*/
	
	bitset<8> extendedSet = encrypt.permutateExtend(rightSet);
	
	extendedSet = encrypt.xor8Bits(extendedSet, keyArray[key1Used]);
	
	splitSets = encrypt.splitSet8(extendedSet);		// splits left set into [0] and right into [1]
	
	bitset<2> s0Result = encrypt.getS0Result(splitSets[0]);
	bitset<2> s1Result = encrypt.getS1Result(splitSets[1]);
	
	bitset<4> tempSet = encrypt.joinSet4(s0Result, s1Result);
	
	tempSet = encrypt.permutate4(tempSet);

	leftSet = encrypt.xor4Bits(leftSet, tempSet);
}


#endif // PLAINENCRYPT_H