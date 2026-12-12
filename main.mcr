cls MyClass
{
	@ _init
	{
		obj1 = 0.5;
		obj2 = 5;
	};
};

myclassvar := MyClass;

fn mul(a, b)
{
	i = 0;
	v = 0;
	until (i < 6)
		{
			v += 1;
			i += 1;
		};
		
	ret (a * b * v);
};

fn add(a, b)
{
	i = 0;
	until (i < 3)
		{
			a = mul(a, 2);

			i += 1;
		};
	ret (a + b);
};

myclassvar.obj1 = add(2, 2);
a = (myclassvar.obj2 * (10 + myclassvar.obj2)) * myclassvar.obj1;
