cls MyClass
{
	@ _init
	{
		obj1 = "hello";
		obj2 = 5;
	};
};

myclassvar := MyClass;

a = myclassvar.obj2 * 10;
