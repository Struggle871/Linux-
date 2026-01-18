#include<stdio.h>
#include<unistd.h>
#include<stdlib.h>
#include<fcntl.h>
#include<sys/types.h>
#include<string.h>
//./copy  srcfile,destfile,pos,blocksize
int main(int argc,char*argv[]){
int blocksize=atoi(argv[4]);
char buf[blocksize];
memset(buf,0,blocksize);
int sfd=open(argv[1],O_RDONLY);
if(sfd==-1){
perror("open srcfile error\n");
return 1;
}
int dfd=open(argv[2],O_RDWR|O_CREAT,0666);
if(dfd==-1){
perror("open destfile error\n");
return 1;

}
lseek(sfd,atoi(argv[3]),SEEK_SET);
lseek(dfd,atoi(argv[3]),SEEK_SET);
int len=read(sfd,buf,blocksize);
write(dfd,buf,len);
close(sfd);
close(dfd);



	return 0;
	}
