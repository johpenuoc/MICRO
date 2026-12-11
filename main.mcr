fn funcname(x)
{
	y = 0;
	until (x < 9)
		{
			y += x;
			
			x += 1;
		};

	if (x > 1)
		{
			y = 9;
		};
};

u = 2;
funcname(u);
