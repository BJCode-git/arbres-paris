
/* Standard library */

#include <stdio.h>
#include <stdlib.h>

/* Personnal headers */

	#include "include/parse_cmd.h"
	#include "include/parse_files.h"

int main(int argc, char **argv){

	Options o;
	parse_cmd(argc,argv,&o);
	handle_data(&o);
	//parse_csv(&o,300000);
	//load_data(&o);
	
	free_dicos();
	return 0;
}