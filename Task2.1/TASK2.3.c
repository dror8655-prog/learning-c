#include <stdio.h>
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

FILE *fout ;
FILE *fin ;
fin = fopen ("infile.txt","w");
fprintf (fin , "THIS IS DROR dkokok ko kokjokok ok ofkdokfokdefo ");
fclose(fin);
fin = fopen ("infile.txt","r");
fout = fopen ("outfile.txt", "w");
removeSpaces(fin,fout);
fclose(fin);
fclose(fout);
}