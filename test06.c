#include <string.h>
#include <stdio.h>
#include <stdlib.h>

extern char **environ;

int bl() {
    int ms01 = 0;
    for(ms01; environ[ms01] != NULL ;ms01++ ){
        printf("%s\n",environ[ms01]);
    }
}

int stv(const char *naa, const char *vaa) {
    int ms00 = 0;
    while (environ[ms00]) ms00++;

    //拼接字符串长度
    size_t Fsiz = (strlen(naa) + strlen(vaa) + 2);
    char* ys_hs = malloc(Fsiz);
    sprintf(ys_hs,"%s=%s",naa,vaa);
    
    char** sz_01 = malloc((ms00 + 2) * sizeof(char*));
    for(int i = 0; environ[i]; i++){
        sz_01[i] = environ[i];
    }
    
    sz_01[ms00] = ys_hs;
    sz_01[ms00+1] = NULL;
    environ = sz_01;
    return 0;
}

int main(){
    char* path = NULL;
    if((path = getenv("USERAA")))
        printf("USERAA = %s\n", path);

    stv("USERAA", "Hello");

    if((path = getenv("USERAA")))
        printf("USERAA = %s\n", path);
    return 0;
}