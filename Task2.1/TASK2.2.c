#include <stdio.h>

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


void main()
{
    int n = 25;
int COUNTS[25]={0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0};
FILE *fout ;
fout = fopen ("filename2.txt","w");
fprintf (fout , "AABCDEEFFGHHHIIJKLLLMMMMNOOOOOOPPPPPPQRSTTTUVWSYYYYYZZZZZZZZZ");
fclose(fout);
fout = fopen ("filename2.txt","r");
COUNTS[25]=letterFreq(fout,COUNTS);
for(int i=0;i<n;i++)
printf("This is new COUNTS: %d\n",COUNTS[i]);
fclose(fout);
}