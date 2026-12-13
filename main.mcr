cls PrevClass
{
	@ _init
	{
		ohyeah = 100.8;
	};
};

cls MyClass :: PrevClass
{
	@ _init
	{
		obj1 = 0.5;
		obj2 = 5;
	};
};

myclassvar := MyClass;



a = (myclassvar.obj2 * (10 + myclassvar.obj2)) * myclassvar.PrevClass.ohyeah;
