#ifndef ENCRYPTFUNCS_H
#define ENCRYPTFUNC_H

using namespace std;

class EncryptFunctions {
public:
   
   	EncryptFunctions() 
   	: p10	{3,5,2,7,4,10,1,9,8,6}
   	, p8 	{6,3,7,4,8,5,10,9}
   	, ip 	{2,6,3,1,4,8,5,7}
   	, ep 	{4,1,2,3,2,3,4,1}	
   	, s0	{{1,0,3,2}, {3,2,1,0}, {0,2,1,3}, {3,1,3,2}}
   	, s1	{{0,1,2,3}, {2,0,1,3}, {3,0,1,0}, {2,1,0,3}}
   	, p4	{2,4,3,1}
   	, ipInv	{4,1,3,5,7,2,8,6}
   	{
		// because all perm arrays are needed at some point anyway, 
   		// we initialize all of them in the constructor in one go
	}
   
	bitset<10> permutate10(bitset<10>);
	array<bitset<5>, 2> splitSet10(bitset<10>);
	bitset<5> leftShiftKey(int, bitset<5>);
	bitset<10> joinSet10(bitset<5>, bitset<5>);
	bitset<8> permutate8(bitset<10>);
	bitset<8> permutateInit(bitset<8>);
	array<bitset<4>, 2> splitSet8(bitset<8>);
	bitset<8> permutateExtend(bitset<4>);
	bitset<8> xor8Bits(bitset<8>, bitset<8>);
	bitset<2> getS0Result(bitset<4>);
	bitset<2> getS1Result(bitset<4>);
	bitset<4> joinSet4(bitset<2>, bitset<2>);
	bitset<4> permutate4(bitset<4>);
	bitset<4> xor4Bits(bitset<4>, bitset<4>);
	void switchBitSets(bitset<4>&, bitset<4>&);
	bitset<8> joinSet8(bitset<4>, bitset<4>);
	bitset<8> permutateInitInverse(bitset<8>);
	
private:
	int p10[10], p8[8], ip[8], ep[8], p4[4], ipInv[8];
	int s0[4][4], s1[4][4];
};

bitset<10> EncryptFunctions::permutate10(bitset<10> set) {
	
	bitset<10> permutatedSet;
	
	// for each bit
	for (int i = 0; i < 10; i++) {	
		
		// 10 - p10 Index | for working with left most significant bit sets		
		int permutatedIndex = 10 - p10[i];
		
		// set the permutated bits according to the bits in the initial set
		permutatedSet[9-i] = set[permutatedIndex];
	}

	cout << "Bits after p10(): " << permutatedSet << endl;
	
	return 	permutatedSet;
}

array<bitset<5>, 2> EncryptFunctions::splitSet10(bitset<10> set){
	
	array<bitset<5>, 2> splitSets;
	
	for (int i = 0; i < 5; i++) {		
		splitSets[0][4-i] = set[9-i];	// left half extraction
		splitSets[1][4-i] = set[4-i];	// right half extraction
	}
	
	cout << "Split sets\nLeft: " << splitSets[0] << "\nRight: " << splitSets[1] << endl;
	
	return splitSets;
}

bitset<5> EncryptFunctions::leftShiftKey(int amnt, bitset<5> set) {
	
	bitset<5> shiftedSet;
	
	for (int i = 0; i < 4; i++) {
		shiftedSet[4-i] = set[3-i];
	}

	shiftedSet[0] = set[4];
	
	amnt--;
	if (amnt != 0) {
		return leftShiftKey(amnt, shiftedSet);
	}
	else {
		cout << "The shifted set: " << shiftedSet << endl;
		return shiftedSet;
	}
}

bitset<10> EncryptFunctions::joinSet10(bitset<5> leftSet, bitset<5> rightSet) {
	
	bitset<10> joinedSet;
	
	for (int i = 0; i < 5; i++) {
		joinedSet[9-i] = leftSet[4-i];
	}
	
	for (int i = 0; i < 5; i++) {
		joinedSet[4-i] = rightSet[4-i];
	}

	cout << "The joined set: " << joinedSet << endl;

	return joinedSet;	
}

bitset<8> EncryptFunctions::permutate8(bitset<10> set) {
	
	bitset<8> permutatedSet;

	for (int i = 0; i < 8; i++) {	
		
		int permutatedIndex = 10 - p8[i];
		
		permutatedSet[7-i] = set[permutatedIndex];
	}

	cout << "Bits after p8(): " << permutatedSet << endl;

	return 	permutatedSet;
}

bitset<8> EncryptFunctions::permutateInit(bitset<8> set) {
	
		bitset<8> permutatedSet;

	for (int i = 0; i < 8; i++) {	
		
		int permutatedIndex = 8 - ip[i];
		
		permutatedSet[7-i] = set[permutatedIndex];
	}

	cout << "Bits after pi(): " << permutatedSet << endl;

	return 	permutatedSet;
}

array<bitset<4>, 2> EncryptFunctions::splitSet8(bitset<8> set) {
	
	array<bitset<4>, 2> splitSets;
	
	for (int i = 0; i < 4; i++) {		
		splitSets[0][3-i] = set[7-i];	// left half extraction
		splitSets[1][3-i] = set[3-i];	// right half extraction
	}
	
	cout << "Split sets\nLeft: " << splitSets[0] << "\nRight: " << splitSets[1] << endl;
	
	return splitSets;
}



bitset<8> EncryptFunctions::permutateExtend(bitset<4> set) {
	
	bitset<8> permutatedSet;
	
	for (int i = 0; i < 8; i++) {
		
		int permutatedIndex = 4 - ep[i];
		
		permutatedSet[7-i] = set[permutatedIndex];
	}
	
	cout << "Bits after ep(): " << permutatedSet << endl;
	
	return permutatedSet;
}

bitset<8> EncryptFunctions::xor8Bits(bitset<8> plainText, bitset<8> key) {
	
	cout << "Bits after xor8Bits(): " << (plainText ^ key) << endl;
	return plainText ^ key;
}

bitset<2> EncryptFunctions::getS0Result(bitset<4> set) {
	
	bitset<2> rowSet, colSet;
	
	// extract first and last bits (for row extractio)
	rowSet[1] = set[3];
	rowSet[0] = set[0];
	
	// extract middle two bits (for col extraction)
	colSet[1] = set[2];
	colSet[0] = set[1];
	
	// using the values to get the resulting S0 output
	int result = s0[rowSet.to_ulong()][colSet.to_ulong()];
	
	cout << "Extracted int from S0 table: " << result << endl;
	
	bitset<2> bresult(result);
	return bresult;
}

bitset<2> EncryptFunctions::getS1Result(bitset<4> set) {	// see above func for commented logic
	
	bitset<2> rowSet, colSet;
	
	rowSet[1] = set[3];
	rowSet[0] = set[0];
	
	colSet[1] = set[2];
	colSet[0] = set[1];
	
	int result = s1[rowSet.to_ulong()][colSet.to_ulong()];
	
	cout << "Extracted int from S1 table: " << result << endl;
	
	bitset<2> bresult(result);
	return bresult;
}

bitset<4> EncryptFunctions::joinSet4(bitset<2> leftSet, bitset<2> rightSet) {
	
	bitset<4> joinedSet;
	
	joinedSet[3] = leftSet[1];
	joinedSet[2] = leftSet[0];
	joinedSet[1] = rightSet[1];
	joinedSet[0] = rightSet[0];

	cout << "The joined set: " << joinedSet << endl;

	return joinedSet;
}

bitset<4> EncryptFunctions::permutate4(bitset<4> set) {

	bitset<4> permutatedSet;

	for (int i = 0; i < 4; i++) {	
		
		int permutatedIndex = 4 - p4[i];
		
		permutatedSet[3-i] = set[permutatedIndex];
	}

	cout << "Bits after p4(): " << permutatedSet << endl;

	return 	permutatedSet;
}

bitset<4> EncryptFunctions::xor4Bits(bitset<4> leftSet, bitset<4> fkSet) {
	
	cout << "Bits after xor4Bits(): " << (leftSet ^ fkSet) << endl;
	return leftSet ^ fkSet;
}

void EncryptFunctions::switchBitSets(bitset<4>& leftSet, bitset<4>& rightSet) {
	
	bitset<4> tempSet = leftSet;
	leftSet = rightSet;
	rightSet = tempSet;
	
	cout << "Swap Complete...\nLeft Bits: " << leftSet << " Right Bits: " << rightSet << endl;
}

bitset<8> EncryptFunctions::joinSet8(bitset<4> leftSet, bitset<4> rightSet) {
		
	bitset<8> joinedSet;
	
	for (int i = 0; i < 4; i++) {
		joinedSet[7-i] = leftSet[3-i];
	}
	
	for (int i = 0; i < 4; i++) {
		joinedSet[3-i] = rightSet[3-i];
	}

	cout << "The joined set: " << joinedSet << endl;

	return joinedSet;
}

bitset<8> EncryptFunctions::permutateInitInverse(bitset<8> set) {
	
	bitset<8> permutatedSet;

	for (int i = 0; i < 8; i++) {	
		
		int permutatedIndex = 8 - ipInv[i];
		
		permutatedSet[7-i] = set[permutatedIndex];
	}

	cout << "Bits after piInv(): " << permutatedSet << endl;

	return 	permutatedSet;
}


#endif // ENCRYPTFUNCS_H