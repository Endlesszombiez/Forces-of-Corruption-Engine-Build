#include "path.hpp"
#include <cstdlib>
namespace foundation {
void Split_Path(const char* path,char* drive,char* directory,char* name,char* extension){::_splitpath(path,drive,directory,name,extension);}
void Make_Path(char* path,const char* drive,const char* directory,const char* name,const char* extension){::_makepath(path,drive,directory,name,extension);}
}
