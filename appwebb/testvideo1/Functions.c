
#include<stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <stdexcpt.h>
#include <ctype.h>

#define  MAX_TAILLE_STRING 2024 << 10
char  * m_custom(char * m)
{

    m = (char  *) malloc (sizeof (char ) * MAX_TAILLE_STRING);
    return m ;
}




int caseSensitive(int cas_sensitive , const char a ,const char b)
{

    return (cas_sensitive == 0 ? (tolower(a) == tolower(b)) : (a==b)  );
}

int findPattern(const char s[], int si ,  size_t n , const char *pattern , int case_sentivie , int str_from_right)
{
    int STATUS= -1 ;
    size_t  lenpattern = strlen(pattern) ; 
    size_t srclen =strlen(s) ;

    int   i =si , j = 0 ;
    if(s== NULL || lenpattern  == 0 || srclen == 0) return  -1;
    if(si <0 ||  si >=srclen) return  -1 ;

    if(str_from_right) {

        for ( ;  i >0 ;i--){
            if(i +lenpattern <=srclen ) {
                int match = 1 ;

                for (j= 0 ;j<lenpattern ; j++) {
                    if(!caseSensitive(case_sentivie , s[i+j] ,pattern[j])) {
                          match = 0 ;
                          break;

                    }
                }
                if(match) return i ;
            }
        }
    }else  {

        for (i=si ; i <srclen ;i++) {
            
        }
    }

}

int main(int argc , const char  *argv[])
{


}