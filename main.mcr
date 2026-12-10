buf = ["name", "number"];
my_list = [1, 2, 3, 4];

a = 5;

my_list[3] = buf;
my_list[3, 0] = a;

i = 0;
until (i < 4)
{
my_list[i] = 0;
i += 1;
};
