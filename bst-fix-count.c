#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "bst.h"

unsigned long fix(FILE *fp, long pos){
	if (pos==-1L) return 0;
	if(fseek(fp, pos,SEEK_SET)!=0){
		fprintf(stderr, "Error: fseek failed at position %ld\n", pos);
		exit(1);
	}
	node n;
	if (fread(&n, sizeof(node), 1,fp)!=1){
		fprintf(stderr, "Error: Cannot read node at position %ld\n",pos);
		exit(1);
	}
	unsigned long left_c=fix(fp,n.left);
	unsigned long right_c=fix(fp, n.right);

	n.count=left_c+right_c+1;
	if(fseek(fp, pos,SEEK_SET)!=0){
		fprintf(stderr, "Error: fseek before fwrite failed at position %ld\n", pos);
		exit(1);
	}
	if (fwrite(&n, sizeof(node),1, fp)!=1){
		fprintf(stderr, "Error: fwrite failed at position %ld\n",pos);
		exit(1);
}

	return n.count;

}

int main(int argc, char *argv[]){
	if (argc!=2){
		fprintf(stderr,"Error: bst-fix.c argument not valid.\n");
		return 1;
	}
	FILE *fp=fopen(argv[1], "r+b");
	if (!fp){
		fprintf(stderr,"Error: Cannot open file %s\n", argv[1]);
		return 1;
	}
	
	fix(fp, 0);
	fclose(fp);
	return 0;

}