#include <stdio.h>

#define MAX_UNIVERSE_SIZE 100

int readInteger(const char *prompt, int *value)
{
	printf("%s", prompt);
	return scanf("%d", value) == 1;
}

int findElement(const int universe[], int size, int value)
{
	int i;

	for (i = 0; i < size; i++) {
		if (universe[i] == value) {
			return i;
		}
	}

	return -1;
}

void displayElements(const int universe[], const int bits[], int size)
{
	int i;
	int first = 1;

	printf("{ ");
	for (i = 0; i < size; i++) {
		if (bits[i]) {
			printf("%s%d", first ? "" : ", ", universe[i]);
			first = 0;
		}
	}
	printf(" }\n");
}

void displayBitString(const int bits[], int size)
{
	int i;

	if (size == 0) {
		printf("(empty)");
		return;
	}

	for (i = 0; i < size; i++) {
		printf("%d", bits[i] != 0);
	}
}

int readUniverse(int universe[], int *size)
{
	int i;
	int value;
	int count;
	char prompt[80];

	if (!readInteger("Enter the number of elements in U (0-100): ", &count)) {
		return 0;
	}
	if (count < 0 || count > MAX_UNIVERSE_SIZE) {
		printf("The universe size must be between 0 and %d.\n",
			MAX_UNIVERSE_SIZE);
		return 0;
	}

	*size = count;
	for (i = 0; i < count; i++) {
		for (;;) {
			sprintf(prompt, "Enter U element %d: ", i + 1);
			if (!readInteger(prompt, &value)) {
				return 0;
			}
			if (findElement(universe, i, value) != -1) {
				printf("U must not contain duplicate elements. Try again.\n");
				continue;
			}
			universe[i] = value;
			break;
		}
	}

	return 1;
}

int readSubset(const char *name, const int universe[], int universeSize,
	int bits[])
{
	int count;
	int i;
	int value;
	int index;
	char prompt[80];

	sprintf(prompt, "Enter the number of elements in %s (0-%d): ",
		name, universeSize);
	if (!readInteger(prompt, &count)) {
		return 0;
	}
	if (count < 0 || count > universeSize) {
		printf("The subset size must be between 0 and %d.\n", universeSize);
		return 0;
	}

	for (i = 0; i < universeSize; i++) {
		bits[i] = 0;
	}

	for (i = 0; i < count; i++) {
		for (;;) {
			sprintf(prompt, "Enter element %d of %s: ", i + 1, name);
			if (!readInteger(prompt, &value)) {
				return 0;
			}
			index = findElement(universe, universeSize, value);
			if (index == -1) {
				printf("%d is not in U. Try again.\n", value);
				continue;
			}
			if (bits[index]) {
				printf("%d is already in %s. Try again.\n", value, name);
				continue;
			}
			bits[index] = 1;
			break;
		}
	}

	return 1;
}

void displaySet(const char *name, const int universe[], const int bits[],
	int size)
{
	printf("%s bit string (in U order): ", name);
	displayBitString(bits, size);
	printf("\n%s elements: ", name);
	displayElements(universe, bits, size);
}

void displayOperation(const char *name, const int universe[],
	const int bits[], int size)
{
	printf("\n%s\n", name);
	printf("Bit string (in U order): ");
	displayBitString(bits, size);
	printf("\nElements: ");
	displayElements(universe, bits, size);
}

int main(void)
{
	int universe[MAX_UNIVERSE_SIZE];
	int setA[MAX_UNIVERSE_SIZE] = { 0 };
	int setB[MAX_UNIVERSE_SIZE] = { 0 };
	int result[MAX_UNIVERSE_SIZE];
	int universeSize;
	int choice;
	int i;

	printf("Set operations using bit vectors\n");
	if (!readUniverse(universe, &universeSize) ||
		!readSubset("A", universe, universeSize, setA) ||
		!readSubset("B", universe, universeSize, setB)) {
		printf("\nInvalid or incomplete input. Exiting.\n");
		return 1;
	}

	printf("\nBit strings use the element order in U: { ");
	for (i = 0; i < universeSize; i++) {
		printf("%s%d", i == 0 ? "" : ", ", universe[i]);
	}
	if (universeSize == 0) {
		printf("(empty)");
	}
	printf(" }\n\n");
	displaySet("A", universe, setA, universeSize);
	displaySet("B", universe, setB, universeSize);

	do {
		printf("\nMenu\n");
		printf("1. Display A and B\n");
		printf("2. A union B\n");
		printf("3. A intersection B\n");
		printf("4. A difference B\n");
		printf("0. Exit\n");
		if (!readInteger("Enter your choice: ", &choice)) {
			printf("\nInvalid or incomplete input. Exiting.\n");
			return 1;
		}

		switch (choice) {
		case 1:
			displaySet("A", universe, setA, universeSize);
			displaySet("B", universe, setB, universeSize);
			break;
		case 2:
			for (i = 0; i < universeSize; i++) {
				result[i] = setA[i] || setB[i];
			}
			displayOperation("A union B", universe, result, universeSize);
			break;
		case 3:
			for (i = 0; i < universeSize; i++) {
				result[i] = setA[i] && setB[i];
			}
			displayOperation("A intersection B", universe, result,
				universeSize);
			break;
		case 4:
			for (i = 0; i < universeSize; i++) {
				result[i] = setA[i] && !setB[i];
			}
			displayOperation("A difference B", universe, result,
				universeSize);
			break;
		case 0:
			printf("Exiting.\n");
			break;
		default:
			printf("Invalid choice. Enter 0-4.\n");
		}
	} while (choice != 0);

	return 0;
}