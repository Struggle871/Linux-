#include<stdio.h>
#include<unistd.h>
#include<stdlib.h>
#include<sys/types.h>
#include<fcntl.h>
#include<sys/wait.h>
//参数验证模块
int Check_pram(const char*srcfile,int PRONUM,int argc){
//1.源文件有效性验证
int error=access(srcfile,F_OK);//返回值!=0表示文件不存在
if(error!=0){
	return 0;
}
//2.进程数量验证
if(PRONUM<2||PRONUM>50){
	return 0;
}
//3.参数数量验证
if(argc<3||argc>4){
return 0;
}
return 1;
}
//任务分割，根据进程数量分片
int Block_cur(const char*srcfile,int PRONUM){
	int fd=open(srcfile,O_RDONLY);
	int size=lseek(fd,0,SEEK_END);
	int BlockSize=size/PRONUM;
//如果产生余数，每个进程多处理一个字节即可
if(size%PRONUM){
BlockSize++;
}
return BlockSize;
}
//创建子进程
int Process_create(const char*srcfile,const char*destfile,int PRONUM,int BLOCKSIZE){
		//1.根据PRONUM创建子进程
		for(int i=0;i<PRONUM;i++){
			int seek_set=i*BLOCKSIZE;
			pid_t pid=fork();
			char strpos[10],strblocksize[10];
			sprintf(strpos,"%d",seek_set);
			sprintf(strblocksize,"%d",BLOCKSIZE);
			if(pid==0){	
			execl("/home/colin/20241119/copy","copy",srcfile,destfile,strpos,strblocksize,NULL);
				}
	}
		return 1;
}
//循环回收
void Process_wait(){
	pid_t zpid;
	while((zpid=waitpid(-1,NULL,WNOHANG))!=-1){

	}
}
//./PROCESS_COPY FILEA FILEB PRONUM
int main(int argc,char*argv[]){
	int pronum=0;
	if(argv[3]==0){
		pronum=3;
	}else{
		pronum=atoi(argv[3]);
	}
	const char*srcfile=argv[1];
	const char*destfile=argv[2];
	if(!Check_pram(srcfile,pronum,argc)){
		printf("参数类型非法\n");
	return 1;
	}
	int blocksize=Block_cur(srcfile,pronum);
	Process_create(srcfile,destfile,pronum,blocksize);
	Process_wait();
return 0;
}
