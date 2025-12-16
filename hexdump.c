 #include <stdio.h>
 #include <stdlib.h>
 #include <unistd.h>

 #define MAX_Buff_SIZE 1024 * 500
 #define IS_PRINTABLE_ASCII(c) ((c) >31 && (c)<127)
 #define NON_PRINTABLE_ASCII ','
 
 typedef size_t usize;
 typedef __uint8_t u8;
 typedef __uint32_t u32;

void hexdump (void *buffer , usize file_size) {
    u8 *data = buffer;
    u32 i,j;
    for (i=0; i<file_size; i++){
        u8 byte = data[i];
        if ( (i%16) == 0) {
            printf("%08x:", i);
        }  

         printf("%02x", byte);

         if (i%8 ==7) printf(" ");
        printf ("%02x", byte);

        if ((i%16) ==15  || (i==file_size-1)) {
          if ((i % 16) != 15) {
    for (j = i + 1; j % 16 != 0; j++) {
        printf("   "); 
        if (j % 8 == 0) printf(" ");
    }
}



            printf("|");

            for (j= (i-( i%16 )); j<=i; j++ ) {
               
                 printf("%c", IS_PRINTABLE_ASCII(data[j]) ? data[j] : NON_PRINTABLE_ASCII );

                
                if (IS_PRINTABLE_ASCII (data[j])) {
                    printf ("%c", data[j]);
                } else {
                    printf (".");
                }
            }
                    printf("\n");
        }

    }
    
    printf("%08x\n", ++i);
   
}


 
 usize file_open_and_read(char *filepath, char *buffer, usize size){
    //TODO :
    if (access(filepath,F_OK)!=0) {
        fprintf(stderr , "[ERROR] File does not exist: %s\n",filepath);
        exit(1);
    }
    FILE *f = fopen (filepath, "rb") ;
    if (f == NULL) {  
        fprintf(stderr, "[ERROR]  %s could not open file",filepath);
        exit(1);
    }  
    // red file size
    usize file_size;
    fseek(f,0l,SEEK_END);
    file_size= ftell(f);
    fseek(f,0L,SEEK_SET);
    printf("%zu\n", file_size);


    if (file_size<=0) {
fprintf(stderr, "[ERROR] file has %zu<0 bytes\n",file_size);
        exit(1);
    } else if(file_size>size)  {
        fprintf(stderr, "[ERROR] file size (%zu) is bigger then max size allow %zu\n bytes",file_size,size);
        fclose(f);
        exit(1);

    }
    fread(buffer, sizeof(char), file_size,f);
    fclose(f);
    
    return  file_size;
 }

 



 int main (int argc , char **argv){
    if (argc !=2) {
        fprintf(stderr, "usage %s <file>", argv[0]);
        exit (1);
    }
    char *filePath = argv[1];
    char buffer [MAX_Buff_SIZE]= {0};

    usize file_size = file_open_and_read(filePath, buffer, MAX_Buff_SIZE);
    printf ("%zu", file_size);
   
    hexdump(buffer,file_size);

    return 0;
 }