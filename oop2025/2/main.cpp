#include "cli/cli.hpp"
#include <iostream>
int main(){
	try{
		PackageManagerCLI cli;
		cli.run();
	} catch (const std::exception& e){
		std::cerr << "fatal error: " << e.what() << std::endl;
		return 1;
	}
	return 0;
}
