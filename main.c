#include "class.h"
#include "class.c"
/* 
Current TODO list (ironic haha)

1. Add creating class file
2. Add condition if that file exists
3. Add classs to file
4. Read classs to file
*/

int main(int argc, char* argv[]) {

	if (argc <=1 ) {
		fileRead();
		listClasses();
		return 0;

	} else if (!(strcmp(argv[1], "-l"))) {
		fileRead();
		listClasses();
		return 0;

    } else if (!(strcmp(argv[1], "-a"))) {
		Class* classCreated = askForClass();
		addClass(classCreated);

    } else if (!(strcmp(argv[1], "-d"))) {
		fileRead();
		deleteClass();
	}
  	
	return 0;
}
