#include <stdio.h>
#include <stdlib.h>

void WriteVersion()
{
#ifndef __WIN32__
	FILE* fp(fopen("version.txt", "w"));

	if (NULL != fp)
	{
		fprintf(fp, "M2_V6 Project\n");
		fprintf(fp, "METIN2 Official Lieke Project: %s\n", __VERSION__);
		fclose(fp);
	}
	else
	{
		fprintf(stderr, "Cannot open version.txt\n");
		exit(0);
	}
#endif
}
