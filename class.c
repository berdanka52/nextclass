
FILE* fileUse(int file_choice) {
	// Here the code is checking whether the file with classs exists. 
	// If it does it does nothing, if it doesn't it creates it.
	char fileDest[256];
	char fileName[256] = "/.todo";
	const char* originalHome = getenv("HOME");

		//Set home path
	if (originalHome == NULL) {
		printf("HOME is not set");
		strcpy(fileDest, fileName);
	} else {
		snprintf(fileDest, sizeof(fileDest), "%s", originalHome); 
		strcat(fileDest, fileName);
	}

	FILE* fptr = NULL;

	switch (file_choice) {

	case 0:
		fptr = fopen(fileDest, "r");
	break;

	case 1:
		fptr = fopen(fileDest, "a");
	break;

	case 2:
		fptr = fopen(fileDest, "w");
	break;

	default:
		printf("Supply a working file_choice to func");
	}

	return fptr;
}

void fileRead() {
	file_choice fileMode = READ;
	FILE* fptr = fileUse(fileMode);
	if (fptr == NULL) exit(1);

	char line[64];
	while(fgets(line, sizeof(line), fptr)) {

				// Check if class amount is too big
		if (classAmount >= MAX_CLASS_AMOUNT) break;

		Class* ptrClass = malloc(sizeof(Class));
		if (ptrClass == NULL) exit(1);
		classArray[classAmount] = ptrClass;

		size_t len = strlen(line) - 1;  //Make len usable so in indexes it points to the last element, null terminator		
		int classPriority = atoi(&line[len - 1]); // Now our priority is an integer
		line[len - 1] = '\0'; // End the line before the priority so it doesn't get printed out
		
		strcpy(ptrClass->name, line);
		ptrClass->priority = classPriority;
		++classAmount; 	
		}

	fclose(fptr);		
}

Class* askForClass() {
	Class* newClass = malloc(sizeof(*newClass));

	printf("Enter class name: ");
	char receivedName[64];
	fgets(receivedName, sizeof(receivedName), stdin);
	strcpy(newClass->name, strtok(receivedName, "\n")); //Remove newline from the string
	int receivedPriority = 0;
	while (!((receivedPriority > 0 ) && (receivedPriority < 4))) {
		printf("Enter class priority(1-3): ");
		if (scanf("%d", &receivedPriority) <= 0) while ((getchar()) != '\n'); // Clear the stdin buffer, otherwise scanf() gets stuck when a character is typed
	}
	newClass->priority = receivedPriority;

	return newClass;
}
void addClass(Class* class) {
	file_choice fileMode = APPEND;
	FILE *fptr = fileUse(fileMode);

	fprintf(fptr, "%s", class->name);
	fprintf(fptr, "%d", class->priority);
	fprintf(fptr, "\n");
	
	free(class);
	fclose(fptr);
}
void listClasss() {
	int arrayLength = sizeof(classArray) / sizeof(classArray[0]);
		
	qsort(classArray, classAmount, sizeof(classArray[0]), comp);
	
	printf("---------------------\n");	
	for (int i = 0; i < arrayLength; i++) {
		if (classArray[i] == NULL) continue;
		printf("Class name: %s\n", classArray[i]->name);
		printf("Class priority: %d\n", classArray[i]->priority);
		printf("---------------------\n");
		free(classArray[i]);
		classArray[i] = NULL;

	}
}
void deleteClass () {
	int arrayLength = sizeof(classArray) / sizeof(classArray[0]);
	int toDelete = -1; // Initialize with a value so the while loop definitely asks the user
	qsort(classArray, classAmount, sizeof(classArray[0]), comp);
	printf("Classs:\n");	
	for (int i = 0; i < classAmount; i++) {
		if (classArray[i] == NULL) continue;
		printf("---------------------\n");
		printf("Class number: %d\n", i);
		printf("Class name: %s\n", classArray[i]->name);
		printf("Class priority: %d\n", classArray[i]->priority);
	}
	printf("---------------------\n");


	 // Loop that ensures that a proper class number is entered						
	while (!((toDelete >= 0) && (toDelete <= 9))) {
		printf("Choose a class to delete: ");
		if (scanf("%d", &toDelete) <= 0) while (getchar() != '\n'); // Clean buffer so scanf() doesn't keep reading same chars that don't get cleaned and get stuck
	}

	// Loop that deletes the class
	for (int i = 0; i < arrayLength; i++) {
		if (classArray[i] == NULL) continue;
		if (i == toDelete) {
			free(classArray[i]);
			classArray[i] = NULL;
			--classAmount;
			break;
		}
	}


	// This part sorts the classs according to their priority and rewrites them in the same file
	FILE* fptr = fileUse(WRITE);
	
	qsort(classArray, arrayLength, sizeof(classArray[0]), comp);
	for (int i = 0; i < classAmount; i++) {
		if (classArray[i] == NULL) continue;
		fprintf(fptr, "%s", classArray[i]->name);
		fprintf(fptr, "%d", classArray[i]->priority);
		fprintf(fptr, "\n");
		free(classArray[i]);
		classArray[i] = NULL;
	}

	fclose(fptr);
}

