
/* Standard library */

#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>
 

/* Personnal headers */

	#include "include/parse_cmd.h"
	#include "include/parse_files.h"

int main(int argc, char **argv){
	signal((int) SIGSEGV,clean_exit_on_sig);

	Options o;
	parse_cmd(argc,argv,&o);
	print_options(&o);
	handle_data(&o);
	//parse_csv(&o,300000);
	//load_data(&o);
	
	//free_dicos();
	return 0;
}