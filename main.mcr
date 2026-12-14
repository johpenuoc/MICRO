cls Tuning
{
	@ _init
	{
		step = 2;
		limit = 10;
	};
};

cls Runner :: Tuning
{
	@ _init
	{
		boost = 3;
		penalty = 1;
	};
};

fn adjust_score(current, delta)
{
	next_val = current + delta;
	ret (next_val);
};

r := Runner;
items = [2, 5, 8, 11];
idx = 0;
acc = 0;

while (idx < 4)
{
	val = items[idx];

	if (val < r.Tuning.limit)
	{
		val = adjust_score(val, r.boost);
	};
	else
	{
		val = adjust_score(val, (0 - r.penalty));
	};

	if (val > 10)
	{
		acc += (val * r.Tuning.step);
	};
	else
	{
		acc += val;
	};

	idx += r.penalty;
};
