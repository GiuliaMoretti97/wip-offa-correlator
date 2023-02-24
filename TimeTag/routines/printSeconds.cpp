
//INPUT:
//int seconds		entire number of seconds
//int picoseconds	fractional part in picoseconds < 10E+12

int printSeconds(int seconds, int picoseconds)
{	
	
	if ( seconds*picoseconds < 0)
	{
		printf("ERROR! entire and fractional part must be sign coherent);
		exit(0);
	}
	int s = abs(seconds);
	int p = ans(picoseconds);

	int digits = 0;
	number = p;
   	while(number != 0) 
	{
      		number = number / 10;
      		digits++;
   	}
	
	string sp;
	sp = to_string(p);
	
	
	printf("\n %d seconds + %d picoseconds: \n", seconds, picoseconds);
	

	return 0;
}
