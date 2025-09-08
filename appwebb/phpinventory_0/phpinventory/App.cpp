#include <iostream>
#include <fstream>
#include <sstream>
#include <windows.h>
#include <cstdlib>
#include <cstdio>
#ifdef _WIN32
#include<direct.h>
#define getcwd _getcwd 
#else  
#include <unistd.h>
#endif 

using namespace std;


char *getcwd_c(char *buffer , size_t size )
{
    DWORD retResult = GetCurrentDirectoryA(size, buffer);
    if(retResult==0)
    {
        cerr<< "error get  current work dir"<<endl ; 
        return NULL ;
    }

    return buffer;
}


int copyfileToCurrent (const char  * targetFile , const char *sourceFilename)
{

    char cwd [1024];
    if(!getcwd(cwd,sizeof(cwd))){

        cerr << "error  unable to get current  working dir " <<endl ;
        return -1;
    }

    string targetPath = string (cwd) + "/" + targetFile ;
    ifstream ifs_  (sourceFilename) ;
    if(!ifs_.is_open()){
          cerr <<"eeror  hanling "<<endl ;
          return -1;
    }
    string lines  ; 
    stringstream ss ;
    ss << ifs_.rdbuf();
    ifs_.close();
    char * m = (char  *) malloc(sizeof(char) * targetPath.length());

    ofstream ofs(m,std::ios::app );
    if(!ofs.is_open()){
         cerr<< "error unable to open target file " <<endl ;
         return -2 ;

    }
    lines = ss.str();
    ofs <<   lines ; 
    ofs.close();

    return  1;


}
int main( int   argc , const char *argv[])
{

    FILE  * output=NULL;
    const char* filename = "C:\\Users\\g702306\\Desktop\\Banc_BWC_RGW V1.0.7\\Python2G.txt";
    const char* otput = "apptest2G.txt";
    int result = copyfileToCurrent(otput, filename);
    if (result == 1) {
        std::cout << "File copied successfully.\n";
    }
    else {
        std::cout << "File copy failed.\n";
    }
  char *cwdd =  NULL ;
  size_t s = 1 ;
   cwdd  = getcwd_c (cwdd , s) ;

   if(cwdd !=NULL)
       cout << cwdd <<endl ;

    return 1 ;
}