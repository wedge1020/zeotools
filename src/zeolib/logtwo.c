unsigned char logtwo(unsigned int input)
{
    unsigned char log = 0;

    if (input == 0)
        log = 0;
	else
	{
		while( input != 1 )
		{
			input = input >> 1;
			log++;
		}
	}

    return(log);
}
