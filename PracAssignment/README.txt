-----
S-DES Practical Assignment - Information Security

By Cooper Peek; StuID: 22093312

Created 27/09/20225
-----


---- General Architecture ----

"encryptFuncs.h" file contains singular encryption functions/units. Such functions inlude permutation and bit shift functions. 

Both "keyEncryph.h" and "plainEncrypt.h" compile these functions into a complete s-des system. These files are then called together
in the main source file.

"keyEncrypt.h" generates Key 1 and 2 within constructor and stores each as properties of the class for instant access 
at any point in the encryption process.
----


---- How To Use ----

Ensure that the binary has execution permissions. In a Linux terminal, use "cd" to navigate to the program folder 
that contains the binary file ("s_des") and invoke the following:

	sudo chmod +x s_des

You are now ready to run the program. Use the following syntax to run the program:

	./s_des <8-bit text> <10-bit key>
	
Note: 
8-bit text is the set of 8-bits (1's and 0's) that you wish to encrypt/decrypt. 10-bit key is a set of 10 1's and 0's
that will be used as the key for encryption/decryption.

Once running, you will be prompted regarding whether you want to encrypt of decrypt.
----

EXAMPLE OF USAGE:

	./s_des 10101010 1010101010


