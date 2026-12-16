inner_zero = [10, 20];
inner_one = [30, 40];
grid = [inner_zero, inner_one, 50];
idk = "hello (a + b)!";

fn func(a){ ret (a + 1); };

fn func(a)
{
    if (a > 9)
        {
            ret (a);
        };
    b = func(a + 1);
    ret (b + 1);
};

fn func(a)
{
    if (a > 9)
        {
            ret (a);
        };
    b = func(a + 1);
    ret (b + 1);
};

b = (1 + 2);
