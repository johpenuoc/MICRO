inner_zero = [10, 20];
inner_one = [30, 40];
grid = [inner_zero, inner_one, 50];

fn process_grid(mat, offset)
{
    mat[0, 1] = (mat[0, 1] + offset);
    mat[1, 0] = (mat[1, 0] * 2);

    total = 0;
    i = 0;
    while (i < 2)
    {
        total += mat[i, 0];
        i += 1;
    };

    if (!(total == 0))
    {
        total += mat[0, 1];
    };
    else
    {
        total = 1;
    };

    ret (total);
};

result = process_grid(grid, 5);
