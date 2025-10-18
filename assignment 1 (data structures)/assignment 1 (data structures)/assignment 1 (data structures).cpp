#include <iostream>
#include <iomanip>
#include <cstring>
using namespace std;

// for encoding
char* encode(char* message, int *shift) {
	int* len = new int(strlen(message)); // damchirda sigrdze (didi xani vifiqre rogoor amomego named variablis gareshe)
	char* encoded = new char[*len + 1]; // axali array encoded mesijistvis +1 for the null terminator

	// needed two helper pointers
	char* readptr = message; // original mesijs kitxulobs
	char* writeptr = encoded;

	// loopavs arrays dasarulamde using '\0' 
	while (*readptr != '\0') {
		if (*readptr >= 'a' && *readptr <= 'z') {
			*writeptr = ((*readptr - 'a' + *shift) % 26) + 'a'; // for lowercase letters
		}
		else if (*readptr >= 'A' && *readptr <= 'Z') {
			*writeptr = ((*readptr - 'A' + *shift) % 26) + 'A'; // for uppercase 
		}
		else {
			*writeptr = *readptr; // numbers, mdzime-wertili etc..
		}
		readptr++;
		writeptr++;// gadadian next char elementze
	}
	*writeptr = '\0';
	delete len; // freeing as much memory as possible
	return encoded; // abrunebs aw ukve encoded mesijs
}
char* decode(char* message, int* shift) {
	int* len = new int(strlen(message)); // encode rogorc vqeni msgavsi logika nothing different
	char* decoded = new char[*len + 1]; 

	char* readptr = message; 
	char* writeptr = decoded;

	// loopavs arrays dasarulamde using '\0' 
	while (*readptr != '\0') {
		if (*readptr >= 'a' && *readptr <= 'z') {
			*writeptr = ((*readptr - 'a' - *shift + 26) % 26) + 'a'; // for lowercase letters
		}
		else if (*readptr >= 'A' && *readptr <= 'Z') {
			*writeptr = ((*readptr - 'A' - *shift+26) % 26) + 'A'; // for uppercase 
		}
		else {
			*writeptr = *readptr; // numbers, mdzime-wertili etc..
		}
		readptr++;
		writeptr++;// gadadian next char elementze
	}
	*writeptr = '\0';
	delete len; // freeing memorey
	return decoded; 
}

int main()
{
	cout << setw(78) << "*****Welcome to the engima program!*****" << endl; // did i just center my first DIV ??? :D
	char* message = new char[100]; // allocates memory (stringistvis)
	cout << "Please enter the message: ";
	cin.getline(message, 100); // reads a line of text (stringistvis)
	char* choice = new char[2];//dynamic memory so the user can tell the program what to do
	int* shift = new int; // for encoding users choice shifts
	cout << "Enter shift value (1-25): ";
	while (true) {
		cin >> *shift;
		cin.ignore();//newline character mrcheboda, amitom output orjer gamodioda (invalid character ro ewereboda)

		if (*shift>=1 && *shift <= 25) {
		break;
		}
		else {
			cout << "invalid choice choose between (1-25)" << endl;
		}
	}
	while (true) { // loop to let the user make choices 
		cout << "Enter 'E' to encode" << endl; 
		cout << "Enter 'D' to decode" << endl;
		cout << "Enter 'X' to exit" << endl;

		cin.getline(choice, 2); // archevans kitxulobs


		if (strcmp(choice, "X") == 0 || strcmp(choice, "x") == 0) { // had to use strcmp because you cant compare char arrays with ==
			cout << "exiting...." << endl;
			break;
		}
		else if (strcmp(choice, "E") == 0|| strcmp(choice, "e") == 0) {
			char* encodedM = encode(message, shift);// idzaxebs encodeds, romelsac vinaxav (raici raxdeba da momavalshi ra dagvchirdeba)
			cout << "Encoded message: " << encodedM << endl;// aw ukve outputting it
			delete[] encodedM; // freeing memory
		}
		else if(strcmp(choice, "D") == 0  || strcmp(choice, "d")==0) {
			char* decodedM = decode(message, shift);// idzaxebs decodes, igive nairad vinaxav
			cout << "Decoded message: " << decodedM << endl;
			delete[] decodedM; 
		}
		else {
			cout << "Invalid choice, please try again." << endl;
		}

	}
	delete[] message; // freeing memory
	delete[] choice;
	delete shift;

	return 0;
}
