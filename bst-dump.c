#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "bst.h"

void printTree(FILE *fp, long pos){
	if (pos==-1L) return;
	if (fseek(fp, pos, SEEK_SET)!=0){
		fprintf(stderr, "Error: fseek failed at position %ld\n",pos);
	}
	node n;
	if (fread(&n, sizeof(node),1,fp)!=1){
		fprintf(stderr, "Error: fread failed at position %ld\n",pos);
	}
	printTree(fp,n.left);
	
	printf("key=\"%s\" pos=%ld count=%lu left=%ld right=%ld\n", n.key, pos, n.count, n.left, n.right);
	printTree(fp,n.right);
}

int main(int argc, char **argv){
	if (argc!=2){
		fprintf(stderr, "bst-dump: Number of Args not valid.\n");
		return 1;
	}
	FILE *fp=fopen(argv[1], "rb");
	if (!fp){
		fprintf(stderr, "Error: Cannot open file %s\n", argv[1]);
		return 1;
	}
	
	printTree(fp, 0);
	fclose(fp);
	return 0;
}