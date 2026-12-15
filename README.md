# MICRO - Massively Important Coding Repository Origin

Despite how pretentious the name is, this is not a massively important coding repository origin for anything. It is right about being of 'coding' and a 'repository', and I suppose it's an 'origin' to itself. Anyways, this is my awful programming language written purely in C, MICRO!


## What is MICO?
MICRO is a high-level, dynamically typed language written in C. It has had 1.5 months of development up until this point, so it's in its early years.

MICRO is a side project for me that I find quite enjoyable. Nonetheless, I'm planning on making this a fully featured language, and with enough time I plan on making it similar to Python or Java, band with the plans I have in mind, it'll evolve into something very different than to what it is now.

## Syntax Guide
The syntax is meant to be easy to understand and intuitive.

### Variables
Assigning a variable is like any other dynamically-typed language:

```
a = 5;
b = "Hello, world!";
c = 10.5 - 6;
d = (6 * 0.5 * (3 + 104));
```

You may have noticed the verbosity of that final expression, `d`. The reason is that, for a few reasons, MICRO does **not** performance multiplication, division, or any other operation in any specific order. You must surround what you want calculated first with brackets. It will follow that order.

This was implemented as such not only for simplicity, but because in every language I would program in, I always surrounded multiplications and divisions and whatever in brackets, yaknow, 'just in case'. It was an implementation to fit my habits, and I think it a good one for verifying mathematical operations are happening in the correct order.

```
a = 5 - 4 - 3;
```

The operation will be done in the order of 5 - 4, then 1 - 3 (or (5 - 4) - 3).

---

Variables can also be assigned to other variables:

```
a = 5;
b = a;
c = b - a;
```

---

### Lists

Like any other variable-list, you simply do:

```
my_list = [1, 4, 0.5, "hello"];
```

However, at the moment, because 'lists' aren't technically a thing in my language, you can't initialize a list in the form:

```
my_list = [1, [9, 8], 2, 3];
```

Rather, you must:
```
_ = [9, 8];
my_list = [1, _, 2, 3];
```

To then access element inside of a list, you write it in the form:

```
_ = [9, 8];
my_list = [1, _, 2, 3];

elem = my_list[1, 0];
```

---

### Operations
In MICRO, operations and conditions are pretty much the same as in any other language, with a few slight differences.

To compute a greater/less than, greater/less than or equal to, equivalent, not equal to, is the same as many other languages:

```
a = ((b <= c) != 0);
```

To compute ands and ors, you simply use `& |`, so:

```
a = ((b | c) & d);
```

### Loops
To create a loop in MICRO, you simply write:

```
while [condition]
{
  # code goes here
};
```

It is good practice to surround the condition in brackets.

There is also no `for` loop. While is the only one given.

Because of that, when writing a while loop, you must:

```
i = 0;
while (i < 10)
{
  i += 1;
};
```

This would be the standard way to create a loop in MICRO.

---

### If statements
If statements in MICRO are almost 1:1 how they are in C:

```
if ((1 < 5) & (0.5 - 0.7 > 0.1))
{
  # code goes here
};
else if ...
{
  # code goes here
};
else
{
  # code goes here
};
```

Also, just to note: after **every** brace comes a semicolon. It's unconditional. 

---

### Functions
To create a function, you do:

```
fn big(x, y)
{
  # code goes here
};
```

Each function has its own scope. The only global variables it can see are classes. Besides that, it cannot see any other variables made outside of the function.

---

### Returning
To return, you must write `ret`, followed by the returning values, surround by brackets.

```
fn big(x, y)
{
  a = x + y;
  b = x * y;

  ret (a, b);
};
```

---

### Classes
In MICRO, classes aren't really **full** classes. They're more similar to structs.

```
cls Big
{
  @ _init
  {
    obj1 = "Hello, big";
    obj2 = 10.04;
  };
};
```

`cls` is the keyword for defining a class. `@ _init` is the constructor. Though, technically, it is actually just some metadata for a scope. You can write `@` with a keyword after it, followed by a scope, and MICRO will treat that scope differently. In this case, `@ _init` tells MICRO "this scope is holding values to be stored inside this class. Don't just process the scope and forget about it."

You **cannot** write functions inside of a class. You can write more scopes with metadatas, but classes don't support owning any functions.

---

### Inheritence
To inherit, you write:

```
cls Human
{
  @ _init
  {
    limbs = 4;
    intelligence = 100;
    speed = 20;
    strength = 10;
  };
};

cls Person :: Human
{
  @ _init
  {
    name = "";
    age = 0;
    sick = 0;
  };
};

jacob = Person;
jacob.name = "jacob";
jacob.age = 37;

if (!(jacob.sick))
{
  jacob.Human.strength = 5;
};
```

As you can see, in that if-statement, to access the inherited class, we type the variable-assigned name for the main class, and then we type the proper name for the inhertited class (BTW, it is **case sensitive**).
