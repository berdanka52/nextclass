FILE* fileUse(int file_choice) {
	// Here the code is checking whether the file with classs exists. 
	// If it does it does nothing, if it doesn't it creates it.
	char fileDest[256];
	char fileName[256] = "/.classes";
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
	

	struct tm* ptrTimeStruct;
	time_t t = time(NULL);
	ptrTimeStruct = localtime(&t);

	int current_wday = ptrTimeStruct->tm_wday;
	int current_hour = ptrTimeStruct->tm_hour;
	int current_minute = ptrTimeStruct->tm_min;

	int class_wday;
	int class_hour;
	int class_minute;
	char class_room[ROOM_NAME_LENGTH + 1];
	char class_name[MAX_CLASS_LENGTH];
	int class_name_length;

	file_choice fileMode = READ;
	FILE* fptr = fileUse(fileMode);
	if (fptr == NULL) exit(1);

	char line[64];
	Class* prevClass;

	Class* firstClass = NULL;

	while(fgets(line, sizeof(line), fptr)) {
		// Check if class amount is too big
		if (classAmount >= MAX_CLASS_AMOUNT) break;

		char stringContainer[64]; // This will be used to convert hours and minutes from strings to integer, also to copy the room and the name of the class
		size_t len = strlen(line) - 1;  //Make len usable so in indexes it points to the last element, null terminator	

		// Copy the week day
		class_wday = line[0] - '0' ; // Convert the weekday number to an integer. We substract ASCII '0' from ASCII wday number to get integer for the weekday


		// Copy the hour
		memcpy(stringContainer, &line[1], 2);
		stringContainer[2] = '\0';	
		class_hour = atoi(stringContainer);
		
		// Copy minutes
		memcpy(stringContainer, &line[3], 2);
		stringContainer[2] = '\0';
		class_minute = atoi(stringContainer);

		// Copy the room name
		memcpy(stringContainer, &line[5], ROOM_NAME_LENGTH);
		stringContainer[ROOM_NAME_LENGTH] = '\0';
		strcpy(class_room, stringContainer);

		// Copy the class name
		class_name_length = MAX_CLASS_LENGTH - ROOM_NAME_LENGTH - 5; // 5 is here for the weekday + hours + minutes
		memcpy(stringContainer, &line[ROOM_NAME_LENGTH + 5], class_name_length);
		stringContainer[class_name_length] = '\0';
		strcpy(class_name, stringContainer);
		
		// 2 cases - either the next class is today or tomorrow

		// If tomorrow:
		// if (displayNextClass == 1) {
		Class* ptrClassToDisplay = malloc(sizeof(Class));
		
		if (ptrClassToDisplay == NULL) continue;
		strcpy(ptrClassToDisplay->name, class_name);
		strcpy(ptrClassToDisplay->room, class_room);
		ptrClassToDisplay->hour = class_hour;
		ptrClassToDisplay->minute = class_minute;

		ptrClassToDisplay->ptrPrevClass = prevClass;
		
		if (prevClass != NULL && ptrClassToDisplay->ptrPrevClass != NULL) ptrClassToDisplay->ptrPrevClass->ptrNextClass = ptrClassToDisplay;
		if (prevClass == NULL) firstClass = ptrClassToDisplay;

		prevClass = ptrClassToDisplay;
		// displayNextClass = 0;
			// break;	
		// }

		// If the day
		// If today:
		/* if (class_wday == current_wday) {
			
			struct tm* ptrClassToDisplayTime = malloc(sizeof(Class));

			ptrClassToDisplayTime->tm_min = class_minute;
			ptrClassToDisplayTime->tm_hour = class_hour;

			// Now filling current values so the difference can be calculated
			ptrClassToDisplayTime->tm_sec = ptrTimeStruct->tm_sec;
			ptrClassToDisplayTime->tm_mday = ptrTimeStruct->tm_mday;
			ptrClassToDisplayTime->tm_mon = ptrTimeStruct->tm_mon;
			ptrClassToDisplayTime->tm_year = ptrTimeStruct->tm_year;
			ptrClassToDisplayTime->tm_yday = ptrTimeStruct->tm_yday;
			ptrClassToDisplayTime->tm_isdst = ptrTimeStruct->tm_isdst;
			
			double timeDiff = difftime(mktime(ptrTimeStruct), mktime(ptrClassToDisplayTime));

			// This checks if the next class exists
			if (timeDiff <= 0) {
				Class* ptrClassToDisplay = malloc(sizeof(Class));
				if (ptrClassToDisplay == NULL) continue;
				strcpy(ptrClassToDisplay->name, class_name);
				strcpy(ptrClassToDisplay->room, class_room);
				ptrClassToDisplay->hour = class_hour;
				ptrClassToDisplay->minute = class_minute;
				classArray[classAmount] = ptrClassToDisplay;
				++classAmount;
				break;
			} */ 
		} else if (class_wday > current_wday) {
			displayNextClass = 1;
		}
	}

	fclose(fptr);		
}

int comp(const void *a, const void *b) {
	const Class *class_a = *(Class* const *)a;
	const Class *class_b = *(Class* const *)b;

    if (class_a == NULL || class_b == NULL ) {
		if (class_a == class_b) return 0;
		return class_a == NULL ? 1 : -1;
	}

	if (class_a->name < class_b->name) return 1;
    if (class_a->name > class_b->name) return -1;
    return 0;
}

Class* askForClass() {
	Class* newClass = malloc(sizeof(*newClass));

	printf("Enter class name: ");
	char receivedName[64];
	fgets(receivedName, sizeof(receivedName), stdin);
	strcpy(newClass->name, strtok(receivedName, "\n")); //Remove newline from the string
	int receivedHour = -1;
	int receivedMinute = -1;
	int receivedWday = -1;
	char receivedRoom[ROOM_NAME_LENGTH + 1];
	while (!(strlen(receivedRoom) == ROOM_NAME_LENGTH)) {
		printf("Enter class room (Chars-> 5: ");
		fgets(receivedRoom, sizeof(receivedRoom), stdin);
	}
	
	while (!((receivedWday >= 0 ) && (receivedWday <= 6))) {
		printf("Enter class weekday (0-6, 0 being Sunday): ");
		if (scanf("%d", &receivedHour) <= 0) while ((getchar()) != '\n'); // Clear the stdin buffer, otherwise scanf() gets stuck when a character is typed
	}
	while (!((receivedHour >= 0 ) && (receivedHour <= 24))) {
		printf("Enter class hour (0-24): ");
		if (scanf("%d", &receivedHour) <= 0) while ((getchar()) != '\n'); // Clear the stdin buffer, otherwise scanf() gets stuck when a character is typed
	}

	while (!((receivedMinute >= 0 ) && (receivedMinute <= 60))) {
		printf("Enter class minute (0-60): ");
		if (scanf("%d", &receivedMinute) <= 0) while ((getchar()) != '\n'); // Clear the stdin buffer, otherwise scanf() gets stuck when a character is typed
	}
	
	strcpy(newClass->room, strtok(receivedRoom, "\n"));
	newClass->hour = receivedHour;
	newClass->minute = receivedMinute;

	return newClass;
}
void addClass(Class* class) {
	file_choice fileMode = APPEND;
	FILE *fptr = fileUse(fileMode);

	fprintf(fptr, "%s", class->name);
	fprintf(fptr, "%s", class->name);
	fprintf(fptr, "\n");
	
	free(class);
	fclose(fptr);
}
void listClasses() {
	// No filtering for now
	printf("---------------------\n");
	for (int i = 0; i < arrayLength; i++) {
		if (classArray[i] == NULL) continue;
		printf("Class name: %s", classArray[i]->name);
		printf("Class room: %s\n", classArray[i]->room);
		printf("Class time: %02d:%02d\n", classArray[i]->hour, classArray[i]->minute);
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
		printf("Class room: %s\n", classArray[i]->room);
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


	// This part sorts the classs according to their name and rewrites them in the same file
	FILE* fptr = fileUse(WRITE);
	
	qsort(classArray, arrayLength, sizeof(classArray[0]), comp);
	for (int i = 0; i < classAmount; i++) {
		if (classArray[i] == NULL) continue;
		fprintf(fptr, "%s", classArray[i]->name);
		fprintf(fptr, "%s", classArray[i]->name);
		fprintf(fptr, "\n");
		free(classArray[i]);
		classArray[i] = NULL;
	}

	fclose(fptr);
}

