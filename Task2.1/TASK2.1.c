#include <stdio.h>

int countLines(FILE *filename)
{

int lines=0;
char check;

while ((check=fgetc(filename))!= EOF)
{
if (check == '\n')
lines++;
}
return lines;

}

int letterFreq(FILE *filename , int COUNTS[])
{


char check;

while ((check=fgetc(filename))!= EOF)
{
if (check == 'A')
COUNTS[0]++;
else if (check == 'B')
COUNTS[1]++;
else if (check == 'C')
COUNTS[2]++;
else if (check == 'D')
COUNTS[3]++;
else if (check == 'E')
COUNTS[4]++;
else if (check == 'F')
COUNTS[5]++;
else if (check == 'G')
COUNTS[6]++;
else if (check == 'H')
COUNTS[7]++;
else if (check == 'I')
COUNTS[8]++;
else if (check == 'J')
COUNTS[9]++;
else if (check == 'K')
COUNTS[10]++;
else if (check == 'M')
COUNTS[11]++;
else if (check == 'N')
COUNTS[12]++;
else if (check == 'L')
COUNTS[13]++;
else if (check == 'O')
COUNTS[14]++;
else if (check == 'P')
COUNTS[15]++;
else if (check == 'Q')
COUNTS[16]++;
else if (check == 'R')
COUNTS[17]++;
else if (check == 'S')
COUNTS[18]++;
else if (check == 'T')
COUNTS[19]++;
else if (check == 'U')
COUNTS[20]++;
else if (check == 'V')
COUNTS[21]++;
else if (check == 'W')
COUNTS[22]++;
else if (check == 'X')
COUNTS[23]++;
else if (check == 'Y')
COUNTS[24]++;
else if (check == 'Z')
COUNTS[25]++;
}
return 0;

}

void removeSpaces (FILE *infile, FILE *outfile)
{
char check;

while ((check=fgetc(infile))!= EOF)
{
if(check!=' ')
fputc(check,outfile);


}


}


void main()
{
int numLines;
FILE *fout ;
fout = fopen ("filename.txt","w");
fprintf (fout , "THIS\n IS\n DROR\n");
fclose(fout);
fout = fopen ("filename.txt","r");
numLines=countLines(fout);
printf("This is The number of line: %d\n",numLines);
fclose(fout);

    int n = 25;
int COUNTS[25]={0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0};
FILE *fouter ;
fouter = fopen ("filename2.txt","w");
fprintf (fouter , "AABCDEEFFGHHHIIJKLLLMMMMNOOOOOOPPPPPPQRSTTTUVWSYYYYYZZZZZZZZZ");
fclose(fouter);
fouter = fopen ("filename2.txt","r");
COUNTS[25]=letterFreq(fouter,COUNTS);
for(int i=0;i<n;i++)
printf("This is new COUNTS: %d\n",COUNTS[i]);
fclose(fouter);


FILE *fouterr ;
FILE *fin ;
fin = fopen ("infile.txt","w");
fprintf (fin , "THIS IS DROR dkokok ko kokjokok ok ofkdokfokdefo ");
fclose(fin);
fin = fopen ("infile.txt","r");
fouterr = fopen ("outfile.txt", "w");
removeSpaces(fin,fouterr);
fclose(fin);
fclose(fouterr);
}