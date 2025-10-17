#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string>


typedef struct {
    char* data;  // owned buffer
    size_t size;          // number of bytes read (not counting the NUL)
} FileBuffer;

FILE* yyin;
char* yytext;
int yyleng;
FileBuffer fb;
#define INTEGER 2
#define VARIABLE_NAME 1
#define BUFFERSIZE 1024


#include <stdio.h>
#include <stdlib.h>



static void fb_free(FileBuffer* fb) {
    if (fb && fb->data) { free(fb->data); fb->data = NULL; fb->size = 0; }
}

/* Returns 0 on success, nonzero on failure. */
int read_entire_file(const char* path, FileBuffer* out) {
    if (!path || !out) return 1;
    out->data = NULL; out->size = 0;

    fopen_s(&yyin,path, "rb");
    if (!yyin) return 2;

    if (fseek(yyin, 0, SEEK_END) != 0) { fclose(yyin); return 3; }

    long len = ftell(yyin);
    if (len < 0) { fclose(yyin); return 4; }

    if (fseek(yyin, 0, SEEK_SET) != 0) { fclose(yyin); return 5; }

    size_t size = (size_t)len;
    char* buf = ( char*)malloc(size + 1);  // +1 ensures NUL
    if (!buf) { fclose(yyin); return 6; }

    size_t nread = fread(buf, 1, size, yyin);
    fclose(yyin);

    if (nread != size) { free(buf); return 7; }

    buf[size] = '\0';  // safe sentinel; not counted in out->size
    out->data = buf;
    out->size = size;
    return 0;
}

/* Example usage:
int main(void) {
    FileBuffer fb;
    if (read_entire_file("input.txt", &fb) == 0) {
        // For text
        printf("File has %zu bytes\n", fb.size);
        // printf("%s\n", fb.data); // if it is valid text
        fb_free(&fb);
    } else {
        fprintf(stderr, "Failed to read file\n");
    }
}
*/


int yylex(){

    static int ptr=0;    
    static char lastcharacter;

    if ( ptr >0 )    {
        fb.data[ptr] = lastcharacter;
    }

    yyleng = 0;
    int state = 0;
    while ( ptr<fb.size){
	    switch (state){
	    case 0:
            if ( isalpha(fb.data[ptr]) ){
                state = 1;
                yytext = &(fb.data[ptr]);
                yyleng++;
            }
            else if ( isdigit(fb.data[ptr])){
                state = 2;
                yytext = &(fb.data[ptr]);
                yyleng++;
            }
            ptr++;
            break;
	    case 1:
            if ( isdigit(fb.data[ptr]) || isalpha(fb.data[ptr])){
                yyleng++;
                ptr++;
            }
            else{
                lastcharacter = fb.data[ptr];
                fb.data[ptr] = '\0';
                return 1;	            
            }
            break;
	    case 2:
            if (isdigit(fb.data[ptr]) ) {
                yyleng++;
                ptr++;
            }
            else {
                lastcharacter = fb.data[ptr];
                fb.data[ptr] = '\0';
                return 2;
            }            
            break;
	    default:
            break;
		    
	    }        
    }

	
    return 0;
}


void main(int argc, char* argv[]){
	int token;
    
    read_entire_file(argv[1],&fb);	
	while ((token=yylex())!= 0)	{
		switch (token){
		case INTEGER:
			printf("Match: INTEGER (%s) \n",yytext);
			break;
		case VARIABLE_NAME:
			printf("Match: VARIABLE NAME (%s) \n", yytext);
			break;
			default:
				;
		}
		
	}
	
}




