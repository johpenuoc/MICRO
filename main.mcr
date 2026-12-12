cls MyClass
{
	@ _init
	{
		obj1 = 0.5;
		obj2 = 5;
	};
};

myclassvar := MyClass;

fn add(a, b)
{
	ret (a + b);
};

myclassvar.obj1 = 2;
a = (myclassvar.obj2 * (10 + myclassvar.obj2)) * myclassvar.obj1;
