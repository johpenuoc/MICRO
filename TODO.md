## 16/11/26
### About 10
So far, as it is, the program tokenizes the file and then parses it. 

The function to parse is named as 'stack'. I named it as such because, in code, it functions less like a tree and more as a 2d array whereby the second dimension has 'stacks'. Like this:

[=:[x:[[2:[[/:[3:[7:::

Hence 'stack'.

The code works, at least in the limited testing its been given. So, assuming parse_expr and parse_assignment work correctly, the next steps should be to expand all of the terminal tokens/functions so that you can write more than simple assignments. 

This shouldn't be massively difficult. Largely, most code is comprised of expressions, statements, assignments, and the rest is a mix or only a little different (I'm only talking in the context of parsing). For example, [IF: [STMT: [CODE: [(optional)ELSE:. The STMT is a comparison (x == y?), which will use the same logic as parse_assignment, just opposite in order. 

That will be the next step. But as of right now, the basic tokenize system and basic parsing system works. Functionally it cannot actually execute the code right now, of course. However, that very difficult part will come soon.

### 11:30
parse_expr WORKS! I mean, I've tested it fairly thoroughly, though I'm sure it isn't completely robust and perfect. But maybe it is! Kinda scared to fully checked because I've gotten a 'programmers high' when code actually works. And strangely I understand it xD. Regardless, now that parse_expr works, I need to move onto the next stage of development: everything else! Expressions and assignments work, so I suppose the next thing would be to get statements working? Not entirely sure yet. Anyways, it's lunch time.

### 15:30
Pretty cool! Now, it understands what I call 'linkers'. That is player.x, conn.port, something.something_else.another_something_else. Pretty cool I think! The next step is to introduce functions. It should be able to recognise a function, its arguments, when it's in an expression and when its simply being called. It should also be able to handle expressions inside of the function. That is, arguments. function(2 + 4, player.x, conn.port, ...); I think it'll be more or less the same as the parse_expr and parse_IDlinker. Honestly, I believe most of it will be, considering that the algorithm is very generalised. 

Time to get coding! I'm plugged in.

### 16:34
Currently, the parse_func is proving to be slightly more difficult. I don't believe that's because of complexity, but rather my being not prudent; I hadn't thought it through very deeply. 

I will continue coding.

### 17:14
I believe it to be working right now. It's dinner time, and so I'm not going to be thoroughly testing it today. I'm sure there are logic bugs, but at the moment it works pretty fine.

## 17/11/26
### 8:41
Not going to develop much today. I have some classes and some work to finish. Perhaps later, but not too sure. I also have a test tomorrow, so we will see; I have to revise. 

If I do code today, I will be developing the current code: making it more robust. I know that it 'works' with simple lines of code, for example:

--> function(arg1, arg2, arg3.obj1, 1 + 4 / (8 * 0.5));

but thats it. Im not sure whether

--> function(arg1, function2(arg1, 1 + 4 * (0.5 - 1)), player.x);

would work. Hence making it more robust. We will see. I do believe that, if it doesn't work, a more thorough reworking of the program will have to commence. I did kind-of rush it, and I hadn't thought it through. I kinda just thought "I will simply copy-and-paste the code for parse_expr, change it slightly, and hope for the best" xD To be honest, most programming is 'hoping for the best'!

### 8:59
Nevermind. Nothing can stop the coding. Joking. I got everything done pretty quick. There's always far less than i anticipate.

### 9:07
Didn't expect to be back here again. However, pretty quickly, I managed to find the logic bug hiding in my code. Now, when a function is called, it can contain however many functions as arguemtns required, as the recursive system functions properly. 

Next is to see whether it works with linking...

### 9:20
I believe it is now working! So now it recognises:

player.box.movex(dt, ...); 

I do believe linking will also work with

func().something.something

however, I'm not sure I'm going to be implimenting that within my language. [FUNCTION: will not be a class or object which can have attributes. So [DECIMAL: won't do anything. It'll cause an error.

### 9:30
Next shall be... SCOPES.

The main idea being:

{} <-- this is a scope

It will be called in certain statements, but also all around the code -- not jsut in statements. 

[IF:[STMT:[SCOPE:[(optional)ELSE:

SCOPE will just be collecting a bunch of expressions and whatnot. Effectively, you can write anything in a scope. However, whatever was initialized in the scope will be deleted once out of the scope. Unless its writing to something initialized outside of the scope.

### 9:40
I'll carry it on later. REASONS.

### 10:35
I am back (was back about 15 minutes ago...). I've eaten and I've continued development of the 'parse_scope' function. So, it's essentially a rework of the 'stack' function. Essentially, a scope can kind-of be thought of as a mini-program. Seperate (not really but just how I'm thinking of it) from the rest of the program.

### 11:30
I GOT IT WORKING. I haven't really tested it and I'm rushing (I have a class in less than 30 minutes), but anyways, it appears to work. I'm not sure whether scopes in scopes will work, but I'll see to it later. For now, this is fine. Good work!

### 15:04
Just got back from a 2 hour class.

I've added STACK_TYPEs. They mark any NODES with a type like EXPRESSION or FUNCTION or ARGUMENTS. It'll make the interpreter easier to code and it won't have to figure out what anything is doing. It is explicitly stated.

### 15:18
The scan.c preprocessor is flawed. It allows for multiple spaces outside of a string. Got to fix that.

### 15:32
I got to get to class quickly. However, I did indeed fix the problem. 

Next will be IF statements.

### 18:46
Class was incredibly boring.

Anyways, not so much about programming per-say, however, I have come up with a better idea than 'Boloogna'... MICRO. Meaning Massively Important Coding Repository Origin. It's supposed to be a joke if you couldn't tell. It's neither massive, massively important, a massively important repository, or a massively important repository origin... FOR ANYTHING. It is, however, a 'coding' language. 

I should probably get to some actualy coding now, lul.

### 20:24
Apparently I've found another problem with scan.c. Basically, IT DOESN'T RECOGNISE EQUIVALENCE '=='. Genuinly no idea why. I hate running back over old code. I write it poorly, and thus I can never read it again. I won't be able to sleep knowing this is there.

### 21:29 
I have to get to bed. Anyways, I need to fix that RPAREN thing tomorrow, after my test...

## 18/11/26
### 10:56
I started coding maybe about an hour-ish ago. That was right after a test. I definitely aced it. Although, I was very tired and sleep deprived, so I messed up a stupid probability question that's easy as anything. Oh well. Nonetheless, I've fixed both of the previous problems. [IF: statements work properly too now, I think. I still haven't properly tested them, like if statements within if statements. Actually I'm going to do that neow.

### 10:58
It doesn't work.

### 11:01
It works.

Perphaps my next course of action is to impliment else statements? Shouldn't be too hard. All that is is checking for an option ELSE. If it exists, grab it, then save the scope afterwards. If it doesn't exist, exit. There is also the possibility that an else may contain an if afterwards, so if the next token is LBRACE, grab scope. If it is IF, grab another if statement. However, I'm not entirely sure on the best way to order these within the stack. I'll let the program decide and go about its own logic. Then I'll inspect it. If its easy enough to work with once the stack generation is completed, I'll simply leave it. It's not always worth engineering something that's good enough, in my opinion.

### 11:29
I have fully implimented if and else and else-if statements. You can embedd them, or do whatever.

It works similarly to C: if cond scope, else if cond scop, else scope.

### 11:33
Got a phone in the mail, sent by my lovely mom! Gonna go collect it!

### 14:25
The phone is great! It's a Pixel 10. I also had a chicken wrap, onion rings and chips. Yummers.

Anyways, I believe the next development has to do with the parse_condition. So far, it can read simple conditional statements like 2 * 3 == a, or b * a + (4 - 0.5) == c * 0.5, but currently there is no AND or OR or NOT in operation. So conditional statements are quite limited right neow. I think I'm going to implement that.

### 16:32
Haven't implimented it properly (it only works with single if statements). I've somehow broken it all and EVEN WHEN I REVERT BACK it still doesn't work.

### 16:47
I can finally be released from my prison; it works.

Apparently, SOMEWHOW, a little '-1' crept in. I'm not entirely sure how, but I knew that there were no logic bugs. Thus, this code was giving me a headache. Nonetheless, it now works.

AND and OR's can be used in conditional statements in if / if-else statements. 

It works!

### 18:37
I'm back from a food and walk break. I'm feeling pretty good about this.

Basically, what caused the error last time was the smallest of things.

When writing an mmstack to mstack, I was unfortunately not writing it to the furthest index, but instead I was writing it to the second-to-last one. I didn't notice this and I genuinely have no idea how it got in there. But, either way, the code is fully functional now; AND and OR statements work.

Next will be to impliment them with brackets.

### 20:14
The functions of parse_condition have been absorbed by parse_expr. So now, not only can you have "if (a & b | c) & e {}" or something, but you can also declare variables as "a = (b & c) - 1;". 

Pretty cool!

I just need to get the '==' operator working.

### 20:22
I got it fully working! Well, I'll test it more thoroughly after I've gotten a drink. However, so far, it appears to be functional.

### 20:31
I've tested it and it seems to work!

### 20:41
Next-up for development: nots, gthan, lthan

### 20:58
I got the latter two working. NOT... not so far xD. Anyawys, off to bed.

## 19/11/26
### 15:03
I will continue developement on the NOT token. 

I want it to work very simply:
- ! before anything inversts it (!a)
- ! before '(' inverts the expression.
- An invert is to change true to false 
and false to true.

### 15:16
I think I've implemented it? I mean, I used the same logic as LPAREN and RPAREN. You just have to surround whatever it is you're inversing with '()'. If it comes accross a NOT, it just checks for LPAREN next and calls another parse_expr function. Seems pretty simple. Hopefully it's robust!

Now I wonder what is next...

Perhaps a while loop? Or for loop? Or do I just still with a more general 'until' loop?

I think I'm going to go with defining functions!

Time to continue development.

### 15:28
I've also decided on implementing the 'return' token.

### 15:55
It appears that I have implemented the ability to define functions neow. It was quite simple, but many things like this will be. For example, a while loop is checking for a while token, creating a NodeMaster with 'while' as its type, then taking a condition, then a scope, and thats it. The hard part is actually running through the code... But this part is quite easy. Unless you've got to search for a '-1' in 1000 lines of code, that is.

Now I suppose I'll implement the 'until' loop? Why not. Boring but easy and might as well get it done.

### 16:09
THE PARSE_CONDITION FUNCTION ISN'T WORKING AGAIN.

### 16:10
Nevermind :)

### 16:23
Okay, so UNTIL loops have been implemented and defining functions has been too. Didn't take to long, but many things from here-on-out (at the stack level) are merely arranging current functions in different orders.

Gonna go on a walk and grab dinner. The next thing for development will probably be the RETURN token.

### 20:49
I've been out and gone for a little while. Even when I've been in the library, I've just sat and done nothing. Had a wave of motivation, of course. Obviously I had the total opposite. I'm barely recovering right now. Anyways, this death of motivation has strangely given me some clarity; my code is very messy, unorganised, and I've realised that I've been using an array called 'mem', yet kind of used it and kind of haven't? Very strange. Anyways, I've implemented the tokens 'ADD_EQ' and for sub, star and div, of course. So you can now do 

i += 1;

rather than

i = i + 1;

Next shall be... lists!

### 21:11
Lists have been defeated and implemented!

Time to log off :)

### 22:57
I know I said I was logging off but I still have lots of energy.

Anyways, I implemented list accessing, like list[index, index2:.

## 20/11/26
### 14:59
I've just logged on. I'm trying to not make this a diary, but it's somewhat become one...

Next up for development are classes!

"cls Something :: OtherSomething
{
    @ _init
    {
        this.obj1 = "hello";
        this.obj2 = 10;
    }
    
    fn change_obj1(change_to)
        {
            this.obj1 = change_to;
        }
}

a = Something;"

This is how they're going to be structured.

### 16:14
Classes have now been implemeneted!

### 16:22
I've implemented a lot into the parer; classes, functions, function calls, if-else statements, loops, linkers, expressions, variables, scopes... So perhaps I should start on the next stage: processing this stack-data into commands for the interpreter to go through!

### 16:35
=== planing how to compile this properly ===



============================================

### 19:17
I went and ate, walked around, but since then I haven't been coding. Just thinking.

I do have an idea.

The stack is going to be converted into a stream of 'commands'. For example,

x = y * 3;

This would be converted into the stack

:=::x:::*::y::3::

Then this would be converted into the stream

LOAD y, MUL mem:y: 3, PUSH, STORE x

'LOAD' loads something from memory, 'MUL' multiplies two numbers, 'PUSH' puts the last value into memory, 'STORE' puts the latest item in memory and stores it in whatever variable.

 x += function(y) * (5 - 0.5);
 
 LOAD (x), MUL ((LOAD (y), PUSH, LOAD (function)), PUSH, SUB (5 -0.5), ),... I can't be bothered to do the rest, but you get the idea.
 
 or maybe...
 
 x = y * 3;
 
LOAD y
PUSH 3   
MUL      
STOR x

a = y * (func(x) * 0.5); -->
STO , a , MUL , LOAD , y: MUL , FNCALL , x: LITERAL , 0.5:::

### 20:58
Okidokie. I've thought this through a little.

There will be a CMD struct, which contains a type, how many arguments it expects, and the token associated with it.

When initially reading the raw 'bytecode' (it won't be quite bytecode at this stage), it will use ':' to determine when the arguments for a COMMAND has ended. Similar to LPAREN and RPAREN in expressions. Once I get it to this stage, I will convert it into true bytecode. This is an intermedite stage between bytecode and the stack. 

### 23:35
I have NO idea why the code isn't working. Been looking at it for ages. It quite literally makes ZERO sense as to why it isn't running... Why can't I access any index in cmds???

## 21/11/26
### 15:16
WE'RE MAKING BYTECODE BABYYYY

### 16:57
Greetings. As it is, we now can create bytecode for very simple expressions. Take:

a = y * (func(x) * 0.5);

this gets converted into the stack

STACK: :ASSIGNMENT:
                NODE: :EQUAL:-------->:=:
                NODE: :IDENTIFIER:--->:a:
                STACK: :EXPRESSION:
                        STACK: :OPERATION:
                                NODE: :STAR:--------->:*:
                                NODE: :IDENTIFIER:--->:y:
                                STACK: :EXPRESSION:
                                        STACK: :OPERATION:
                                                NODE: :STAR:--------->:*:
                                                STACK: :FUNCTION_CALL:
                                                        NODE: :IDENTIFIER:--->:func:
                                                        STACK: :ARGUMENTS:
                                                                STACK: :EXPRESSION:
                                                                        NODE: :IDENTIFIER:--->:x:
                                                NODE: :NUMBER:------->:0.5:
                                                
which gives us the (unfinished and not ready) pseudo-bytecode:

_PUSH, STACK:2:, INT,

_ID_PUSH, STACK:6:,

_CALL, HASHMAP:FUNC:,

_MUL, STACK:8:, STACK:7:,

_ID_PUSH, STACK:6:,

_MUL, STACK:8:, STACK:7:,

_ID_PUSH, STACK:6:,

_STO, STACK:4:, STACK[7:,

Sweet!

### 20:05
I've been getting on for the past hour or so the development of converting 'stack', or AST tree' into bytecode. It's in a very simple and primitive state, but I was just wanting to get something working that's fairly coherent. I've been laying out how the byte code will work. So far, it works pretty alright!

### 20:26
Next will be to add more commands and to make them more cohesive and generally better!

Going to take a break neow.

BTW, every ':' should be a '[' or ']', but it was messing up the .md formatting.

### 21:25
Okay, I've got it figured out!

We don't reverse the entire tree, but we only rever each sub tree!

### 22:40
It now generates bytecode for pretty simple programs.

Next will be to simply expand that! I will need to add more commands like 'JUMP' so 'until' loops and if-else-statements can work. Then afterwards I will have to build the VM to actually run that code. I can make multiple VM's for multiple platforms, making my language portable too!

I'm not sure whether to begin development on that now. It is a little late, though I'm not tired. I'm just very aware that the following developments will probably take some time. 

## 22/11/26
### 15:39
I have come to a halt.

As it is, if I loop through the stack backwards, for some operations it works perfectly. For others, it messes it up. This is proving to be a little more difficult than I thought.

More planning is needed.

### 15:43
Okay, so I have an idea.

We loop through each 'NODES', but if the 'NODES' contains 'NODE's, then we don't dig in any further.

Inside (where we don't dig any further), we use more recursion to loop through. This will allow function calls and loadings of arguments to happen in the correct order. For example:

if outside_type == FUNCTION_CALL
    recursive:ARGUMENTS NODES: <-- the arguments will be loaded in this recursion
    aastream:CALL:;
    
Actually... I'm not sure if that's compatible with everything. For example, it would make working with scopes incredibly difficult now that I think about it...

I need to plan this more thoroughly.

### 16:16
Bytecode planning...

### 16:26
So I am going to make a function specifically for each possible scenario. For example:

Say we are looping through the stack and we hit an ASSIGNMENT NODES, then we will call bytecode_assignment:stack->UNION.Nodes.node[i]:

At that point, it will give me pinpoint control over what happens during each phase of recursion.

Each function will simply consist of a switch statement and more recursion.

I will implement this later. But I think I have it planned.

Also to state some rules:

HASH -> takes the last value in the stack and uses that as a key
     -> it then consumes that value and then retrieves the next value
     -> it then stores that value in the hash table at the respective key
     
LOAD -> takes the last value in the stack and uses that as a key
     -> it then uses it in the hash table and loads the value onto the stack
     
PUSH -> pushes the last value onto the stack

### 16:43
I've made a primitive and fairly crude start to my implementation. So far, in my head at least, it seems as though it'll work. 

I'm going to head to Church neow. After that and a good meal, I'm going to lock in. By the end of today, some good BYTECODE is going to be generated!

## 23/11/26
### 8:13
Last night I had found some problems that I didn't see before. For example, the parser wouldnt understand 

player.box.centre = new_x; 

or something. Anyways, I fixed that!

Time to continue with the bytecode generator.

### 8:25
If we have something like 

x = 5;

'5' will be sorted in bytecode as:
    LITERAL INT 5,
    PUSH,
    STO x,
    
### 10:12
Okidokie. I have completed the initial, primitive design. It works for very simple assignments like

a = 5; name = "john'...

But, now that the foundations have been laid, the rest should flow quite nicely!

Continuing work.

### 10:24
I have found another bug with parser.c. 

list[6] = ...;

This doesn't work. Going to pause compiler development and patch issue.

### 10:38
I've fixed the issue. However, it is still present in parse_scope. I'll deal with that later.

Back to compiler.c development.

### 10:45
Regarding the bytecode generation for ID linking:

player.box.centrex

in bytecode, this may look like

-- we push each key onto the stack in reverse order
-- we then use LOAD_SEQ 3
-- 3 indicates how many items from the stack we use 
-- LOAD_SEQ places each key into the next loaded hashmap
PUSH centrex
PUSH box
PUSH player
LOAD_SEQ 3
PUSH

### 12:04
Okidokie. The previous note has been implemented.

Given player.data.box.x = 0.5; in the .mcr file, we generate the bytecode:

0.500000 FLOAT,
PUSH

x STRING,
PUSH

box STRING,
PUSH

data STRING,
PUSH

player STRING,
PUSH

LOAD_SEQ 4

Pretty cool!

next will be to convert expressions into bytecode!

I'm going to go grab lunch neow.

Oh, something to note is that the bytecode_IDlinker() will also have to check for certain node types, mainly FUNCTION_CALL. You may have player.box.move(); or something, but I will implement this later.

### 13:25
I'm back from eating my lunch. Now is the time to continue development. First order of business: calling a function at the end of an ID link.

Beginning development neow.

### 13:45
Development has been going well, but I've found another bug in parser.c. 

Patching neow.

### 13:57
Fixed it. But it's still not pathed for parse_scope, but I'll do that later.

Continuing development with that compiler.

### 14:10
The linker is working -- still not for function calls though. I have, however, set it up so that will be easy to implement.

Continuing development.

### 15:06
It has compiled. Theoretically, it 'should' convert code such as

player.box.move() 

into byte code that'll look like

box STRING,
PUSH

player STRING,
PUSH

LOAD_SEQ 2

CALL move

--------------------
LOAD_SEQ will be loading a hashmap stored at box, whereby the key 'move' exists somewhere in there. At that point, the VM will implicitly understand that the previous searches through the hashmap relate to the current function CALL, and will look there first before looking at the general hashmap.

I'm a little tired, so ima go on a walk, buy an energy drink, and let my mind rest. I could've done with more sleep...

### 15:54
I'm back. I ate a snickers, drank some cherry redbell, and walked a fair little bit. Time to lock in.

### 17:17
Okidokie, I believe that it logically works, but I've messed up the bstream vs stream stuff. I've got to redo the fundamental ByteStream struct to fix this...

### 17:46
It works! I had to re-create the ByteSrream struct, but now it's working! TIME TO EAT!! 

## 24/11/26
### 8:53
I a got up a little later due to a workout last night at the GYM. Anyways, time to begin developing again.

Currently, the way it loads something like player.box.move() is by loading each successive object onto the stack, and then loading in a hashtable with each respective object. It then calls the final function. Here's how 'player.box.move();' looks:

box STRING,
PUSH

player STRING,
PUSH

LOAD_SEQ 2
CALL move

However, I'm unsure if this is correct. Because inside a hashtable, a function -- in my design -- will be nothing more than a bytecode address, which the VM will read and 'goto'. hen it will begin executing line-by-line until it finishes. It'll then return to the position it was originally in. 

SO perhaps I want to include 'move' in the LOAD_SEQ? If it is a function, too, I can load in the arguments beforehand. LOAD_SEQ consums each of the PUHSes of each key, so then after calling the function, the top of the stack will contain the arguments.

Gonna begin developing this.

### 9:13
I believe this has been implemented. Now, the function object at the end of something like player.box.move(), move is included in the LOAD_SEQ. Ontop of that, I have ordered the logic such that arguments will be loaded first, but I haven't actually reached that logic yet. I will begin implementing that now.

### 9:34
player.box.move(somearg, linkerarg.links, functionarg(), functionwithargs(arg1));

temporary storage.

### 9:45
It now can handle simple identifier arguments. However, it does it in an order I didn't plan for; it now loads in the arguments AFTER LOAD_SEQ. Technically it should be fine, but I'm going to change it anyways. Here's what it looks like:

move STRING,
PUSH

box STRING,
PUSH

player STRING,
PUSH

LOAD_SEQ 3

LOAD somearg
PUSH

CALL move

### 10:34
Okidokie. I got it working. It loads the arguments before loading in the objects for hashing. AND I re-did the ByteStream struct again. It was getting a little confusing. Nonetheless, It's now been simplified and slightly optimised. Though, true optimisation will be happening when I completely rewrite the entire codebase. This is just to get something working. Performance is not something I care about right now, especially considering I don't know much about C and it's my second project.

### 12:00
I'm back! Time to continue developing processing arguments!

### 12:27
It can now load identifiers, literals, and so the next step will be to load functions and stuff.

### 12:40
Okidokie. As it stands right now, the compiler can take arguments in a function which range from literals to identifiers to linkers. For example:

player.box.move(somearg, "name", 0.5, 4, player.x);

This gets converted into:

LOAD somearg
PUSH

"name" STRING,
PUSH

0.500000 FLOAT,
PUSH

4 INT,
PUSH

x STRING,
PUSH

player STRING,
PUSH

LOAD_SEQ 2

PUSH

move STRING,
PUSH

box STRING,
PUSH

player STRING,
PUSH

LOAD_SEQ 3

PUSH

CALL

Next will be to get the recursion really working; we will pass functions as arguments into other functions, which themselves may contain arguments which could be even more functions!

Continuing development now.

### 13:14
The recursion is working. A function can take many arguments now. The only thing it can't take yet are lists and list-indexes, so either :1, 2, "name"...: and list:index:, but ill get to that now.

### 13:35
I have implemented a 'CONSUME' thingy. Basically, when said after a STO function, it basically takes the previous item in the same (hence consume) and uses that as what to assign to a variable.

### 14:08
I have updated the bytecode_assignments() too now. They work great! So functions, arguments in functions, linkers, assignments, literals, variables -- they are all able to be converted into bytecode nicely now. 

The bytecode is a little lengthy, but I'm purposely using as little commands as I can.

Next up for development: lists and list accessing.

Continuing development.

But first, what would a list look like in bytecode...

LIST ACCESSING:
...............
I'm thinking we do the same thing as we did with linkers:

list[0, 2]; -->

2 STRING
PUSH

0 STRING (we convert it into a string)
PUSH

LOAD list
PUSH

LOAD_SEQ 3
PUSH

Why can't a list simply be a multi-dimensional hashmap underneath with multiple values? Idk, I think I'm just going to stick with doing it this way.

LIST CREATING:
..............
As a list is basically just a multi-dimensional hashmap under-the-hood, I just need to create a spot on the hash map and essentially append each 'argument' into it. That may look like:

list = [1, 5, "name"]; -->

1 INT
PUSH

5 INT
PUSH

name STRING
PUSH

STO_SEQ list 3

Lets get developing!

### 14:48
You can now define lists!

list = [...]

Pretty cool mannnn.

Time to develop list-index-accessing.

### 18:53
I am back and continuing work.

At the moment, the lists work, however they do not work when assining an index of a list to another list. 

Going to fix this bug.

### 19:08
Okidokie. I believe I've gotten it working!

### 19:56
It appears that I've gotten it to a very good start! Scopes now work, you can call functions, have arguments, use lists, indexes to lists, linkers, assignments, and all of that! Next will be if statements, for loops, defining functions, defining classes, calling classes, and some other things!

Taking the source code:
myfunction("something", idsomething, list[7, 2]);

{
    a = player.box.move(world.centre, 0.4, "true");
}

It generates:
SCOPE_START


"something" STRING, PUSH

LOAD idsomething, PUSH

7 INT, PUSH

2 INT, PUSH

list STRING, PUSH

LOAD_SEQ 3, PUSH

LOAD myfunction, PUSH

CALL

SCOPE_START


centre STRING, PUSH

world STRING, PUSH

LOAD_SEQ 2, PUSH

CALL

0.400000 FLOAT, PUSH

"true" STRING, PUSH

move STRING, PUSH

box STRING, PUSH

player STRING, PUSH

LOAD_SEQ 3, PUSH

CALL

STO a, SCOPE_END


SCOPE_END

Pretty cool!!
Logging off for tonight.

### 21:15
I'll be actually logging off soon, but I just wanted to read through some code and hypothesize some things. I'm not really adding to the codebase that much, if anything.

Just to outline the full processing:

Tokenization:
[IDENTIFIER]     myfunction
[LPAREN]         (
[STRING]         "something"
[COMMA]          ,
[IDENTIFIER]     idsomething
[COMMA]          ,
[IDENTIFIER]     list
[LBRACKET]       [
[NUMBER]         7
[COMMA]          ,
[NUMBER]         2
[RBRACKET]       ]
[RPAREN]         )
[SCOLON]         ;
[LBRACE]         {
[IDENTIFIER]     a
[EQUAL]          =
[IDENTIFIER]     player
[DECIMAL]        .
[IDENTIFIER]     box
[DECIMAL]        .
[IDENTIFIER]     move
[LPAREN]         (
[IDENTIFIER]     world
[DECIMAL]        .
[IDENTIFIER]     centre
[COMMA]          ,
[NUMBER]         0.4
[COMMA]          ,
[STRING]         "true"
[RPAREN]         )
[SCOLON]         ;
[RBRACE]         }

STACK: [PROGRAM]
        STACK: [FUNCTION_CALL]
                NODE: [IDENTIFIER]--->[myfunction]
                STACK: [ARGUMENTS]
                        STACK: [EXPRESSION]
                                NODE: [STRING]------->["something"]
                        STACK: [EXPRESSION]
                                NODE: [IDENTIFIER]--->[idsomething]
                        STACK: [EXPRESSION]
                                STACK: [LIST_ACC]
                                        NODE: [IDENTIFIER]--->[list]
                                        STACK: [LIST]
                                                STACK: [EXPRESSION]
                                                        NODE: [NUMBER]------->[7]
                                                STACK: [EXPRESSION]
                                                        NODE: [NUMBER]------->[2]
        STACK: [SCOPE]
                STACK: [SCOPE]
                        STACK: [ASSIGNMENT]
                                NODE: [EQUAL]-------->[=]
                                NODE: [IDENTIFIER]--->[a]
                                STACK: [EXPRESSION]
                                        STACK: [ID_LINKER]
                                                STACK: [ID_LINKER]
                                                        NODE: [DECIMAL]------>[.]
                                                        STACK: [ID_LINKER]
                                                                NODE: [DECIMAL]------>[.]
                                                                NODE: [IDENTIFIER]--->[player]
                                                                NODE: [IDENTIFIER]--->[box]      
                                                        STACK: [FUNCTION_CALL]
                                                                NODE: [IDENTIFIER]--->[move]
                                                                STACK: [ARGUMENTS]
                                                                        STACK: [EXPRESSION]      
                                                                                STACK: [ID_LINKER]
                                                                                        STACK: [ID_LINKER]
                                                                                                NODE: [DECIMAL]------>[.]
                                                                                                NODE: [IDENTIFIER]--->[world]
                                                                                                NODE: [IDENTIFIER]--->[centre]
                                                                        STACK: [EXPRESSION]      
                                                                                NODE: [NUMBER]------->[0.4]
                                                                        STACK: [EXPRESSION]      
                                                                                NODE: [STRING]------->["true"]
                                                                                
SCOPE_START
"something" STRING, PUSH

LOAD idsomething, PUSH

7 INT, PUSH

2 INT, PUSH

list STRING, PUSH

LOAD_SEQ 3, PUSH

LOAD myfunction, PUSH

CALL

SCOPE_START
centre STRING, PUSH

world STRING, PUSH

LOAD_SEQ 2, PUSH

CALL

0.400000 FLOAT, PUSH

"true" STRING, PUSH

move STRING, PUSH

box STRING, PUSH

player STRING, PUSH

LOAD_SEQ 3, PUSH

CALL

STO a, SCOPE_END
SCOPE_END

On github, it won't format so well. But the data and information is, indeed, present.

How should an if-statement be represented in bytecode..? I think I will have to introduce a new command: JUMP, but specifically whether a certain condition is true or not. This will also allow us to tackle loops, which will be the first order of things.

Did a little more than I meant... going to bed now, for real.

## 25/11/26
### 9:45
I've been developing for near-enough the past 45 minutes. Loops are nearly complete for conversion into bytecode, however I need to implement the JUMP command next, which will complete the loop-to-bytecode conversion!

Continuing development.

### 9:49
I have to track each bytecode command now for the jump command to know where to actually jump to.

### 10:15
I have implemented the jump command!

I'm very hungry and have class soon, so I'm going to go, but that is some pretty decent work!

### 11:24
I will be implementing better tackling of multiple scenarios and stacks within conditions and whatnot. Essentially making it more robust.

Continuing development.

### 12:40
I stumbled upon some bugs in the parser. I've patched them. It had problems with list accessing in conditions and scopes. I believe its completely fixed but unsure currently. When I go over everything to optimise, I will improve the current state of it and make it more readable and reliable. And, of course, any bugs left will be patched.

### 12:59
Okidokie. I've gotten loops to somewhat work in their conversion to bytecode, and I've patched some general bugs in the compiler, not to mention to pretty huge bugs in the parser. Nonetheless, this was mainly a patching session as it seems...

### 14:06
This took me ages, but I was patching SO many bugs in the parser... things like:

var1 = link1.link2[5, 4] + link3[6];

Anyways, it appears to work now!! IM RELEASED FROM MY PRISON! How well it's converted into bytecode... no idea! Because I've barely been developing that side of things! But I'll be checking it now.

Continuing development. Or maybe I'll go grab lunch.

### 15:23
I'm back, but my laptop is on 14% and the only plug available is by some girl... I may have to move rapidly.

This mustn't impede development and progress.

### 15:37
A plug has been secured and the bytecode translation is going well! Here:

a = 1;
until !(link1.obj < 10)
    {
        something = variable[2] + b[1];        
        idk = [func(2)];
    };

This gets translated into the bytecode:

SCOPE_START

1 INT, PUSH

STO a, obj STRING, PUSH

link1 STRING, PUSH

LOAD_SEQ 2, PUSH

11 INT, PUSH

LESS_THAN
PUSH

INVERSE
PUSH

JUMP_IF_FALSE 26,
SCOPE_START

2 INT, PUSH

variable STRING, PUSH

LOAD_SEQ 2, PUSH

1 INT, PUSH

b STRING, PUSH

LOAD_SEQ 2, PUSH

ADD
PUSH

STO something, 2 INT, PUSH

LOAD func, PUSH

CALL

STO_SEQ idk,
PROVIDE 1,
SCOPE_END

JUMP_IF_TRUE 23,
SCOPE_END

Pretty cool!

Time to being development on if-statements.

### 16:38
I thought it'd be wiser to complete some basic translation functions, like being able to translate '+=' and '/=' first. I have succeeded by using 'FLAGS' tagged onto the end of every CMD. But for some reason, I'm getting random STO_MUL commands??? No idea where they're coming from.

Patching now.

### 16:41
Nevermind, it was a printing error xD

Logging off and going to grab some food.

### 17:57
I'm back and it's time to begin developing some bytecode for if-statements!

### 20:24
Idk why I thought that'd be exciting. Anyways, it's not 100% done but its somewhat working. Here:

if (x > 5)
    {
        a += 1;
    }
else if (x < 5)
    {
        a += 2;
    }
else if (x > 15)
    {
        a += 2;
    }
becomes

SCOPE_START
LOAD x,
PUSH
5 INT,
PUSH
GREATER_THAN
PUSH
JUMP_IF_FALSE 7,
SCOPE_START
1 INT,
PUSH
STO a,  __ADDEQ__,
SCOPE_END
JUMP_IF_TRUE 27,
LOAD x,
PUSH
5 INT,
PUSH
LESS_THAN
PUSH
JUMP_IF_FALSE 7,
SCOPE_START
2 INT,
PUSH
STO a,  __ADDEQ__,
SCOPE_END
JUMP_IF_TRUE 14,
LOAD x,
PUSH
15 INT,
PUSH
GREATER_THAN
PUSH
JUMP_IF_FALSE 7,
SCOPE_START
2 INT,
PUSH
STO a,  __ADDEQ__,
SCOPE_END
JUMP_IF_TRUE 1,
SCOPE_END

I'm logging off...

### 20:49
I'm back. I'm going to implement that else statement now in bytecode.

Continuing development.

### 20:55
I've implemented them. Next will be defining functions, I suppose?

I'm thinking that we use different ByteStreams for functions and classes. We can then index them and, when called, we simply go to that index. It also means we don't have to worry about jumping to different lines; it simply pauses at the current bytecode address, goes to the respective bytestream function index, and executes that. Once completed, it resumes! Same for classes, too.

Beginning development.

## 26/11/26
### 9:43
I'm now going to fully implement defining functions and defining classes in bytecode translation/conversion.

Continuing development.

### 9:52
I'm thinking that a function's bytecode not only be in a different stream, but that also its information, like argument functions, be 

### 12:12
I suppose I forgot I was writing in the TODOD xD. Anyways, The code was going well, until I realised that I may need to implement a hashmap. That's fine as it isn't incredibly complex or anything, but it was rather how it took me off guard. I was expecting to do that later, so I've been thinking of how to harmonize all of the functions together now. 

I'm going to eat lunch. I'll have a think during that time. But I think I need to develop a hashmap first.

### 13:24
I've been thinking and I've realised that a hashmap is just overengineering. Rather than a hashmap, I can create a function name list. This will contain a function name and the bytecode for its scope. When a function is called, we run CALL, as usual, but we add an address to the end of it and a flag stating whether it's a function or class. We then use that number and flag to go to the correct bytestream list and retrieve the bytestream to execute!

Going to implement this now.

### 14:37
Okidokie, I think I've completed function defintions and calls now. 

Basically, when a function is defined, it saved the scoep and name with an index in a seperate bytestream. Then, when a function is called, it takes the names, searches through that list, pulls the index, and returns the bytecode 'CALL :index: FNCALL'. It will then load whatever index that is from the list, pull the scope, execute, and then return to the main bytestream.

Next will be classes. They will be done in generally the same way. Except the main difference being that the classes, when called, execute the initialization (@ init {}). The initialization contains not only the objects, but there must also be a bytestream stored in there specifically for clas function calls. This will also mean I need to reconsider linkers, maybe? Or maybe not. I do forget that a lot of things are handled behind the scences here that will also be using context to figure things out.

That will be next up for development. However, I'm going to take a small break.

### 15:01
I'm back! Time to begin developing again.

### 15:39
Gotten a decent start on classes, I think.

### 16:34
I'm back. I'm going to continue development.

When a class inherits another class, it will:
Initialize that class and store it inside the hashmap that the current class is creating in its instantiation.

Is that how they're normally done? Or is this something incredibly stupid.

This is the way.

### 17:18
The bulk of the code is complete. It doesn't work... at all, but I've got something down on paper, at least.

### 17:22
Nevermind... it probably doesn't work but the reason why nothing was happening was because the compile function wasn't even being called...

### 17:23
So I'm obviously testing to see whether it works.. well it did up to the point of inheriting a class. I was testing whether it would covert the inhertence into bytecode... well it recognised that the inherited class doesn't exist and exited the program... at least that's some error handling completed on the side!

I'm going to go grab dinner xD 

### 19:18
I'm back from a pretty long break. I don't feel particularly fresh, but I'm ready to code a little bit. Though I am tired, so anything done now will most likely not be up to standard -- though that standard is not high xD.

Continuin development.

### 19:41
Okidokie!! Some actual good news: it appears to be working! Somewhat, I think. It's at least doing what I've coded... what I've coded may be wrong, but its not crashing! Take a look:

cls InheritedClass
{
    @ _init
    {
        this.pigeon = "PIJOHN";
    };
    
    fn ic_function()
        {
            this.pigeon = "PIJOHNS RULE";
        };
};

cls Something :: InheritedClass
{
    @ _init
    {
        this.obj1 = "hello";
        this.obj2 = 10;
    };
    
    fn change_obj(change_to)
        {
            this.obj1 = change_to;
        };
};

This gets translated into the bytecode...

======== COMPLETED BYTECODE TRANSLATION ========

Class/Func name: ic_function
LOAD ic_function,
PUSH
SCOPE_START
"PIJOHNS RULE" STRING,
PUSH
pigeon STRING,
PUSH
this STRING,
PUSH
LOAD_SEQ 2,
PUSH
STO CONSUME,
SCOPE_END

=============================
Class/Func name: InheritedClass
CLASS_INIT InheritedClass,
STO_SEQUEL InheritedClass,  GIVETOCLASS,
SCOPE_START
pigeon STRING,
PUSH
this STRING,
PUSH
LOAD_SEQ 2,
PUSH
SCOPE_END
STO_SEQUEL InheritedClass,  GIVETOCLASS,
SCOPE_START
SCOPE_END

=============================
Class/Func name: change_obj
LOAD change_obj,
PUSH
SCOPE_START
change_to STRING,
PUSH
obj1 STRING,
PUSH
this STRING,
PUSH
LOAD_SEQ 2,
PUSH
STO CONSUME,
SCOPE_END

=============================
Class/Func name: Something
CLASS_INIT Something,
CALL 1,  INHERITS,
STO_SEQUEL Something,  GIVETOCLASS,
SCOPE_START
obj1 STRING,
PUSH
this STRING,
PUSH
LOAD_SEQ 2,
PUSH
obj2 STRING,
PUSH
this STRING,
PUSH
LOAD_SEQ 2,
PUSH
SCOPE_END
STO_SEQUEL Something,  GIVETOCLASS,
SCOPE_START
SCOPE_END

=============================

So far, it works! Even referencing the right indexes for functions and whatnot!

### 19:46
Function calls inside of class functions don't appear to work...

Patching now.

### 20:30
With the way I've designed it, unfortunately, when you attempt to get the name of a function when it's at the end of a linker, like something.func_call(), it's hard to reach. However, the loaded function is in the stack, so in this scenario, I've added an extra flag so that it becomes CALL CONSUME FNCALL. 

Apart from that, it is all working! Now I just need to incorporate class calls, but that is easy enough!

Continuing development.

### 21:23
So, you can now initiate functions! Like this:

id := MyClass; ! Pretty cool! Here's what it will look like:

SCOPE_START
CLASS_INIT Something,
STO a,  CLASSASSIGN,
SCOPE_END

Which is generated from

a := Something;

Nice!

Probably gonna log off... BUT I THINK THE BYTECODE TRANSLATION IS 98% DONE!!! IF NOT 100% DONE! But I know there are probably tens of bugs and whatnot. But it is converting! Honestly surprised I got this far. I haven't used AI, and I used stackoverflow less than 5 times. Neither have I followed a tutorial! I read an article on tokenization, but that's mostly it. I probably should've educated myself better, but at least it means that this is truly mine, I suppose.

Gonna log off now.

## 27/11/26
### 9:48
ATM, for some reason, until loops dont work in functions... 

Patching now.

### 10:44
I just learned how a printf statement can fix code accidentally, and I also patched a bug in the parser.

I would go straight to writing them VM, but I want to stop using malloc and realloc so much and I want to clean up the code, especially while it's fresh in my head. So, before the VM development (as much as I want to do it), I'm going to be cleaning up my code and improving the memory.

Continuing development.

### 13:42
I went and ate lunch and had a lecture. Technically I do have another in less than an hour. I'm not sure whether I'm even going to go. My goodness, it was so incredibly boring. Nonetheless, I'm going to begin the improvements to memory management and clean up some code in my parser and compiler.

Continuing development.

## 28/11/26
### 20:26
Look at that, it's the year 2026 in time!

I haven't really coded today, but I have been at it for the past 1-2 hours or so. Anyways, I've been reading up on arenas and ways of managing memory. A far better and very simple way to do that is with areanas. 

There are other ways and it's quite fun playing around with memory and trying to optimise it! Anyways, I wrote a little wrapper for malloc/calloc and I'll be changing all the little mallocs and reallocs in code!

I was also curious on the time difference, as arenas are supposed to be faster than constantly calling malloc and realloc all the time. So, here's the time for running my code WITHOUT arenas: 

Days              : 0
Hours             : 0
Minutes           : 0
Seconds           : 0
Milliseconds      : 54
Ticks             : 542587
TotalDays         : 6.27994212962963E-07
TotalHours        : 1.50718611111111E-05
TotalMinutes      : 0.000904311666666667
TotalSeconds      : 0.0542587
TotalMilliseconds : 54.2587

That's the time taken to convert the .mcr code:

cls InheritedClass
{
    @ _init
    {
        this.pigeon = "PIJOHN";
    };
    
    fn ic_function()
        {
            this.pigeon = "PIJOHNS RULE";
        };
};

cls Something :: InheritedClass
{
    @ _init
    {
        this.obj1 = "hello";
        this.obj2 = 10;
    };
    
    fn something_func()
        {
            b = 6;
            
            this.ic_function();
            
            a = 5;
        };
};

a := Something;

fn ohyeah(a)
{
    i = 0;
    until (i == 10)
        {
            a.pigeon += "N";
            
            i += 1;
        };
};

ohyeah(a);

Into bytecode.

Okidokie. I'm going to implement the stuff now!

### 20:32
Actually, even though it's not hard (if anything, you could be brain-dead and do it) to change each realloc and malloc into the arenas, it's fairly elngthly considering there's about 3000 lines of code-ish? I'm just going to wake up tomorrow and get it done. I think that's best. I need an early night. Not because I'm tired, but beacuse I need to stop sleeping in xD.

Logging off.

### 00:23
Ended up not logging off. Anyways, it's fully implemented in everything but the compiler. It's also much more robust now!

### 00:35
Okidokie. It's 100% implemented now. No more calling realloc 100 times per function! Now I'm going to time it. The code as been left 100% the same besides adding in alloc and ralloc... LETS TEST!

Days              : 0
Hours             : 0
Minutes           : 0
Seconds           : 0
Milliseconds      : 7
Ticks             : 72267
TotalDays         : 8.36423611111111E-08
TotalHours        : 2.00741666666667E-06
TotalMinutes      : 0.000120445
TotalSeconds      : 0.0072267
TotalMilliseconds : 7.2267

It appears that it's now more than 7 as fast! Pretty cool to actually see. Though, maybe I accidentally did something that had effected the timing. I left in all the same print statements.. I'm not sure, but those are the numbers that I got. Nonetheless, it is certainly an improvement! Of course, though, there is more to do. But I think making sure memory is all good is important. Memory bugs are annoying... SO ANNOYING!

Anyways, I'm logging off now, for real xD

## 29/11/26
### 19:59
Been busy with doing a whole lot of nothing, cleaning, and church! So I've gotten zero coding done. Anyways, I'm just going to run through my poorly written C code and optimise it... or at least try to xD

Continuing development now.

### 20:07
I'm going to be making sto_mstack a stack inline function (I've just learnt about them!). It should help clean up my code while keeping function call overhead down (eventually my interpreter will expand more and more, until I'm probably calling that function thousands of times, hence the regard for function call overhead).

I've also noticed my constant ralloc call. Perhaps I should give each UNION.Nodes.nodes a certain size? So that I'm not constantly pushing memory? It may help.

### 21:00
I've changed xthe constant rallocs and whatnot (and the massive bloat if code) into an inline function. It also reserves a certain amount of memory for each mstack and geometrically increases for every ralloc, which for really large files of code, hopefully that hepls optimises the speed of the parser! 

I'm going to do the same thing with the 'mem' variable now. Oh, and I'll also change strcpy (my own made one) into a much faster method for copying strings xD.

### 21:24
Didn't quite do much with the strcpy, but I have updated the mem and whether it's a copy of a NodeMaster or a pointer passed into a each function. Overally, pretty decent improvements! Mainly because there's much less bloat... about 200-300 lines less xD

### 21:54
Patched a tiny bug. For some odd reason, my scanner wasn't understanding what floats were? Anyways, I accidentally left a realloc rather than a ralloc in my code... I probably should've named it something other than ralloc... they're basically identical...

## 30/11/26
### 8:52
I'm going to be implementing packages today, in the form of:

packge [package name];

It's very simple when the package is another micro file; when you include a package inside your program, it'll compile the other file into bytecode and stick it at the top of your program file where it's called. I thought it the simplest way.

When the file is a C file, the VM will have to handle that. But that will come later!

Beginning development.

### 9:06
That was, as expected, incredibly easy! Time to compile it into bytecode now.

### 9:11
Bad time. Anyways, the bytecode very simply translates it into

IMPORT :file name:

As I said, it will simple compile the other file and add it to the top of the file's bytecode (the file that's calling the other one).

I'm going to continue some optimisations.

### 10:49
I've optimised a few things, however I think the most important thing I've done is scale up the reserve size of memory with the size of the file and the size of a few main structs. Of course, though, this may have to be scaled to other imported file. Or, perhaps, after compiling, I save the data in some kind of file? Even just a txt file? I'm not sure. Might be an idea. It would mean that compilation reserves x amount of memory, while actual runtime can be a little different? I'll have a think on this.

Going to go grab lunch and come back in a little bit.

### 12:09
Okidokie. I'm back. I ate a pretty nice burrito. Is that how you spell 'burrito'? Idk. Anyways, Lets continue programming.

I believe the next thing to implement will be... perhaps begin the VM??

### 12:25
Nevermind. As I was deleting unecessary printf and debugp statements, I broke my code! Looks like another memory bug in the compiler... Yippe!

### 12:45
Fixed it. In the bytecode_condition function, when hitting an expression, it's better to say 'continue;' rather than calling the bytecode_condition again. 

I also apparently couldn't get sanitizers and stuff to work. I'll have to figure that out in the future because print statements sometimes aren't helpful at all!

Now I'll work in the VM??

### 14:53
I only have 5% battery so I'm being fast but I've set up the VM and laid the foundations blah blah blah.

### 16:58
I've been more or less doing nothing for the past hour-ish. I've cleaned up a little code in the common.c and common.h files. I was unaware that structs specfically went in the .h file only. Anyways, I cleaned that up. 

### 17:23
Cleaned some things up, ordered some things around and got the bytestream and bytestreamindex into the pipeline.

Gonna go eat dinner then hit the gym!

## 01/12/26
### 14:05
Merry Christmas!

Time to continue developing the virtual machine. I'm not entirely sure where to continue...

### 14:57
So, I've gotten the general structure for how it'll run through the bytecode: A MASSIVE SWITCH STATEMENT. I honestly didn't know what other way to do it. And, apparently, if you compile with -O2, switch statement become incredibly fast with O(1) time? Something with jumping directly to the case? So I'm going to stick with that as it appears to be pretty fast, though apprently there's faster ways like with goto... though I don't know enough C to truly implement it myself. And I have a rule: only look up something if you actually learn from it. Never look something up simply because you're stuck.

Continuing development.

### 16:03
I did happen to go out on a little walk and grab a ice-cold coke in the middle of winter. Anyways, main.c properly finds the size of the file and can thus allocate the correct amount of memory upfront. So whether the program is large is small, the amount allocated will be scaled along with that size.

### 16:56
I've managed to get a small start on the hashmap. There are many ways to create them; some slow some fast. Anyways, I went with an apparently decent one. 

I might take a bit of a break;

### 19:41
I ate dinner and whatnot. I have been doing a little programming since then, but I also had a few other things to attend to. Nonetheless, now I'm locking in.

Continuing development.

### 20:26
It's the year again! Anyways, I've implemented a 'store' and 'delete' function for the hashmap now.

### 20:34
Just added a 'fetch' function too, now. Pretty important.

### 20:53
I can't really think on how to create the main loop (where the big switch statements are). When SCOPE_START is called, we create a hashmap for those local variables, but then it runs onto the next command. I would needs those local-hashmaps to persists, but that can either be done by allocating memory for them or by running them in the same scope as everything else...

### 21:33
Honestly, haven't been in the mood for coding. My mind just hasn't been thinking properly... not too sure how to describe it. 

I will continue tomorrow.

### 00:01
Did a little extra. Not much. Mostly just thinking and mapping stuff out.

## 10:06
I don't really have long; there's a class at 11 and I've already missed the first one. Anyways, I'm just putting this here cus I need to see this bytecode and my program won't be running properly for a little while.

======== COMPLETED BYTECODE TRANSLATION ========

                SCOPE_START
                LOAD c,
                PUSH
                LOAD b,
                PUSH
                ADD
                PUSH
                STO a,
                SCOPE_END


============= FUNCTIONS // CLASSES ============= 

### 10:28
Not even going to bother to test it. I don't really have time. Anyways, It's compiled so that's a thumbs up from me!

### 15:40
I'm back and ready to continue developing!

### 17:04
I'm trying to go into this head first, but I simply can't do that. I actually have to think it through, unlike the rest of my awful code xD. Going to go grab dinner.

### 18:02
I'm back, I just did a huge burp -- not on purpose. Anyways, now I'm going to continue development. 

### 18:43
YOU HAVE TO BE KIDDING ME. THIS ENTIRE TIME, THOUGH MY CODE IS NOT AND WAS NOT PERFECT, THE REASON FOR VARIABLES MESSING UP UNRELATEDVARIABLES, THE REASON FOR MY STUPID IF STATEMENT NOT WORKING EVEN THOUGH IT WAS PULLING A POINTER, WAS BECAUSE MY ARENA RAN OUT OF MEMORY... I SIMPLY HAD TO INCREASE A NUMBER. I SWEAR TO FAK.

Patched the bug :)

Continuing development. Locking in.

### 19:05
Fixed a little bug, but I'm like 80% sure it may introduce another? I'm not too sure, but it's in the parser, specifically in the main 'stack' function; I've marked it.

### 20:34
Hello, again. It's me. I was trying to sound like Mr. Robot right there. Anyways, I've fixed it or whatever. In the bytecode, when you have variables which aren't linkers or from classes, they use a faster way to load, which is to take an index, go to a pointer-to-pointer list, retrieve that pointer, and then you have your value. This will just be a much faster way toaccess variables like a = 5; rather than using a hashmap for EVERYTHING.

I'm tired. Goodbye.

### 14:21
Today, I woke up late, took a shower, ate lunch, angered my mom, and now I'm coding. Time to lock in.

### 16:58
MY PROGRAM TOOK ITS FIRST BREATH! Here:

PS C:\Users\jhorrg\Documents\C-Projects\MICRO> cmake -S . -B build
-- Configuring done (0.1s)
-- Generating done (0.0s)
-- Build files have been written to: C:/Users/jhorrg/Documents/C-Projects/MICRO/build
PS C:\Users\jhorrg\Documents\C-Projects\MICRO> cmake --build build
[2/2] Linking C executable main.exe
PS C:\Users\jhorrg\Documents\C-Projects\MICRO> ./build/main main.mcr

COMPILER RESERVING      :       0.89KiB
POTENTIAL UPTAKE        :       0.02MiB
STACK: [PROGRAM]
        STACK: [ASSIGNMENT]
                NODE: [EQUAL]-------->[=]
                NODE: [IDENTIFIER]--->[a]
                NODE: [NUMBER]------->[5]


======== COMPLETED BYTECODE TRANSLATION ========

                SCOPE_START
                5 INT,
                PUSH
                STO a,
                SCOPE_END


============= FUNCTIONS // CLASSES =============



================================================


HASHMAP RESERVING       :       1.25KiB

HASHMAP RESERVING       :       1.25KiB
saving: a at pos 12
                SCOPE_START{0} ,
                5 INT,
                PUSH{0} ,
                STO{0} a,
                SCOPE_END{0} ,

LOADED VARIABLE:
INDEX 0;
TYPE STACK
 WITH VALUE 5

this is the moment my programming language took its first breath! with the number 5!

Now, it actually works. I changed some embedded void pointers with structs, so now 'TYPE' actually says 'INT' and whatnot, but how cool is that! This isn't its first words; print will be its first words. But this is its first breath! 

## 4/12/26
### 9:51
It's the next day now. I'm feeling pretty good about the next stages of my language, but I've already got a plan for the future: even if it's a bit hacky, I need to get a working model of my language finished from start to end. Then, I'm going to learn rust (I've been reading on the language and it sounds great!) and attempt to port the language over. It'll be difficult, but I think it's a decent idea.

### 13:51
I went onto coding for about an hour thirty after that. I did get a little done, but since I've had lunch and whatnot.

There is a memory bug in my code. I hate these things... Idk whether I like C or not... It's a love-hate thing.

### 15:19
I've been sitting here staring at this code, changing things around (actually for the better) yet this STUPID MEMORY BUG WONT LEAVE ME ALONE!!!

### 15:21
Just after saying that... I fixed it xD I'm not quite sure why, but apparently changing

m_reg->arr[m_reg->ptr - 1] = m_reg->arr[m_reg->ptr - 2];

over to

m_reg->ptr--;

fixed it? I'm not sure how... but there you go!

Wait, nevermind. It just works more often now. So I'm assuming that there are more than one memory bugs lying around. Anyways, yippe I think?

Wiat, what am I even saying? That logic is in a function that wasn't even being called... I'm actually going insane.

### 15:30
Okidokie I've actually fixed the bug now. CON has an index child, which I never initialized to -1 in the compiler. Oops.

### 15:47
I've added a little reg_ADD function. It crashes the code, but operations like this should be fairly straightforward? We'll see... maybe I'll be plagued by tiredness, staring at a screen with no thoughts in my head, and a memory bug.

### 15:55
Figured it out. Anyways, it can now add numbers! How many in a row? Idk, I've tested it with

a = 5;
b = a + 11;

It outputted 16! So the math checks out.

Gonna try a more complex example now.

### 15:58
There's a problem with the bytecode generation... I'm going to END IT I SWEAR.

### 16:03
Thank s to my genius, I've fixed it with a little recusion. It's all okay... AND IT WORKS WITH ADDING NUMBERS IN SEQUENCE LETS GOOOOO.

### 16:18
OKAY!! You can dofull expression now!!! It'll evaluate them properly!! Here:

a = 5;
b = 8;

d = 4;

c = ((a + b + 1) * 2) / d;

It outputted 7!! INSANE!

### 18:39
I'm back. I'm feeling pretty good about the VM. I know there's probably many problems in my bytecode generation, probably my parser too, but I think I should be able to get a hacky-working model going!

Continuing development.

### 21:31
Okidokie. I'm back after a fair bit of coding. As it stands, you can now have if statements with simple conditions inside, but I'm unsure on how it's working? Not the actual logic that evaluates a condition and goes from there, but I mean how it's getting the GT (greater than) command onto the s_reg and then onto the m_reg with only PUSH?? It's acting really strange. I genuinely have no idea. It's working but IDK how.

Nevermind. Just had a skim read and somehow noticed it. I was PUSHing twice. Oops. Stuck on a problem for like 45 minutes and it's because of THAT. Anyways, yeah you can have if statements now. How it works with more complex conditions? Idk, I'll test it another day. Great progress so far though!

### 22:42
DONT IGNORE!! ================ IMPORTANT ====================
DONT IGNORE!! ================ IMPORTANT ====================
DONT IGNORE!! ================ IMPORTANT ====================
DONT IGNORE!! ================ IMPORTANT ====================
DONT IGNORE!! ================ IMPORTANT ====================
DONT IGNORE!! ================ IMPORTANT ====================
DONT IGNORE!! ================ IMPORTANT ====================
I took a break and walked to buy a dr pepper. Anyways, in the compiler, I need to combine bytecode_subcondition and bytecode_operation. Just for future me.
DONT IGNORE!! ================ IMPORTANT ====================
DONT IGNORE!! ================ IMPORTANT ====================
DONT IGNORE!! ================ IMPORTANT ====================
DONT IGNORE!! ================ IMPORTANT ====================
DONT IGNORE!! ================ IMPORTANT ====================
DONT IGNORE!! ================ IMPORTANT ====================
DONT IGNORE!! ================ IMPORTANT ====================

### 23:19
Okidokie, the conditions thingy is working, but apparently if you try and add a float to an int or whatever, it doesn't like that. I can see in my code where I've went wrong, but I'm going home to get into bed. Pretty alright coding today though!

Goodnight.

## 5/12/26
### 7:75
I won't get much done today because my parents decided to come up and see me (didn't mean that with a bad tone btw). Nonetheless, in the time that I do have, I'm going to figure out the bug from last night -- floats and ints not adding together or something.

Continuing development.

### 8:43
So it now works, more or less. However, there is indeed a problem with converting the tokens 0 . 0 0 0 0 2 into a float. I'm going to have to fix that and probably overhaul the common.c casting functions. Nonetheless, if statements and conditions appear to work now.

### 8:48
Nevermind. Not completely, but they do work 'more' than they did about an hour-ish ago.

I honestly don't know what to take as a win and what to not xD

### 8:54
So the condition thingy IS actually working, whether thats with ints, floats, or a mix (still yet to try multiple conditions in a single one, but it 'should' work). However, there's is a problem with the compiler: if you have 5.2, it'll forget the integer and keep the 0.2. I'll fix that later. Anyways, that's all the coding I could get done for now. I should have time to continue development later. Not sure. We will see.

### 20:22
Had a good day seeing my parents. I've been coding for the past hour but only locked in for about 15 minutes. I patched a bytecode generation bug (for multiple conditions, I emrged the bytecode_subcondition and bytecode_operation together), but it's showed a bug in my VM. I'm having an early night and fixing it tomororw.

Goodnight.

## 7/12/26
### 14:51
Greetings! My workflow or whatever is going to slow down because I'm ditching using my mouse and instead moved over to using Helix. It's a bit simpler than Vim and I want to learn it quickly. Anyways, just thought I'd add context.

Continuing development.

### 17:24
I haven't been coding for an actual long while. I had to go back to my room and grab a drink and whatnot. Anyways, I've fixed the problem regarding conditions. From my testing, conditions fully work now. I should probably optimise the registers though -- make use of the memory of unused variables.

### 17:51
I fixex a little bug where the jump value was completely wrong... turns out I wasn't passing the direct in '7', but taking its ascii value (55) and passing that... Anyways, I've always finixhed the if-else statements in their entirety. So, now, you can write if, else, if-else statements with whatever kind of conditions (no strings yet, though fairly straightforward to add) and it'll work! Next will be either the strings or loops (loops are, especially, an easy additions, since they rely on almost entirely everything that if and else statements rely on).

Anyways, I will be logging off now, since today is Monday, meaning gym day.

Goodbye.

## 8/12/26
### 10:57
I've been at it for maybe the past hour. Anyways, even though it's going well, I need to eventually go back into the compiler and change the bytecode such that you can use ADDEQ and whatnot on linkers and list accesses.

### 11:14
For some reason, it keeps looping round and around, nonstop? I genuinely have no idea why. I'm sure it's something incredibly simple. But who knows.

### 11:55
I know why it isn't working. Basically, when you have a condition and it puts the evaluation into the main register, that gets overwritten, of course. Anyways, when the bytecode hits a JUMP_IF_TRUE command, it checks of the evaluation is still true or not and decides whether to repeat the scope or not. Anyways, the condition isn't in the reigster anymore! So it will have to revaluate... but for that I'd have to go back into the compiler and make it jump further back to the beginning of the condition. 

### 13:03
I'm back from a little walking and lunch. I've fixed the problem I think. Now, with a JUMP_IF_TRUE command, it goes back before the initial condition, such that it can reevaluate it again. Fingers crossed this works. I just need to test it with loops within loops... it may not work there. Going to test it now.

### 13:06
Okidokie! It works. Problem solved. Now hopefully I can get the VM working...

### 13:19
I think I've got until loops (should be renamed to while loops due to how the conditions inside are evaluated) working. However, I have exposed another problem with the compiler, being that -- in an until loop condition -- having (i < c) crashes after loading c?? Going to have to look into this.

### 13:57
In trying to fix the compiler problem (when loading in two variables in a condition), I've somehow broken it even more! Sometimes coding is so frustrating...

### 14:34
So after bashing my head against my desk and doing nothing for about 30 minutes, I found the problem with my code: there was a missing 'break' statement in a switch statement. Lovely.

### 14:52
Okidokie, after some more thorough testing and whatnot, I believe loops are now working! Fantastic.

Next up shall be... I'm not sure. I suppose accessing lists and linkers? Though I can only do linkers after classes (or during)... lists it is, then!

### 15:20
There was a pretty big bug regarding scopes. It was like the parser was unsure whether after an RBRACE '}' there ought to be a semi-colon or not. Anyways, I've updated the syntax and, yes, right braces must always have a semi-colon after them.

### 16:39
I took a pretty decent break -- about 40 minutes. Anyways, I think I'm going to get some coding in before dinner, around 6. I'm thinking of beginning the implementation of lists in the VM now? I'm not sure whether to use hashmaps or not... probably not.

### 17:23
I've added a primitive function (that will probably fail to work for the next ten thousand times) to instantiate a list with values.

I'm going to eat dinner now. I'll continue development afterwards.

### 18:03
I'm back and pretty ready.

Continuing development.

## 9/12/26
### 13:05
I had a maths test this morning. Easy peasy lemon squeezy.

Time to continue development.

### 13:34
Big thing just happened! I've managed to get lists working! Well, only with integers at the moment, and I've only tested one-dimenstional arrays, but this is still progress! Next will be multidimensional arrays, of course. Though, these things become harder to test as they become more complex. Nonetheless, pretty sweet mannnnn.

### 13:45
SOMETHING EVEN BIGGER JUST HAPPENED!! So I was testing my new list functions, and there was a small problem: they were backwards and writing my_list[0] = ... didn't change the original value.

The first part was easy to solve as I just inverted one of the for loops that stores each value upon initialisation. However, the next part required me to finally write the STO__CONSUME__ function. Surprinsgly, it works like a charm! Suspiciously easy... C doesn't hide your mistakes, and so whenever something just works, I'm very skeptical. But, it does appear to work so, if it isnt broken...

### 18:15
I forgot to update my TODO, but basically I've made no progress since then. I've been trying to get multidimensional lists working, but my fundamental architecture doesn't allow for it easily; I never gave 'lists' a type of any kind, so a list it literally a sequence of literals. There is no object, type, or anything of a 'list'. So, at the moment, the clunky work-around that I thought of in my language so to define a list with a temporary variable, say, buf = [...], then store that inside another list, say, my_list = [..., buf, ...]. Like that. 

### 19:07
I have no idea what I'm doing and I'm going insane.

## 10/12/26
### 12:58
Woke up late, but today is a new day. Lets get these lists under control.

Continuing development.

### 14:08
It seems like it could be working? It isn't, but it's trying to trick me into believe that...

### 14:33
OKAY! It's working finally! I don't know how robust it is, but nonetheless, it works! For a decent while, though my code was working, the printing function wasn't! I hate that part of it... but I think lists have been implemented!

### 15:09
I DON'T KNOW WHY THIS IS SO AMAZING, but LISTS WORK!! You can now change the values of indexes within multi-dimensional lists! This is quite insane! It appeared so difficult yesterday, but not anymore. I'm genuinely learning a lot about how C works! Makes me excited to rewrite it all with more planning and better knowledge.

## 11/12/26
### 14:01
I had a bit of a late start today. Nonetheless, the development must continue!

### 15:59
After a while of sitting around, daydreaming a little, then programming for a few minutes (my attention span needs improving), it appears to be calling a function and then running through it? I need to verify whether it's actually working now...

### 16:08
Okidokie. Functions do appear to be working. I'm yet to test things like recursion, and I'm honestly very skeptical because its worked so easily... But nonetheless, I guess there are functions now??

Oh, and I've also found out that  *= doesn't work... genuinely no idea why.

### 19:14
I had dinner, walked for a while, and now I'm back.

Next up is to fix the multiplication, addition etc stuff.

Continuing development now.

### 20:12
Fixed the problem! All the +=, *=.. work now!

## 12/12/26
### 15:07
I completely forgot to write in my TODO... anyways, for the past hour, I've made a primitive implementation to classes. However, because I went head first into this and didn't think a single thing through about classes, classes can't have function now! Well, technically they can. You define the class' objects inside the _init scope, but for functions: you define them outside the class' scope and will have to pass in the class object in order to use it. That's pretty much it! I'll make some more scope-metadatas so that you can do more with a function and be able to integrate them into a class much better. So there kinda is and kinda isn't classes at the moment. Though, once I get inheritence working (which will be the next thing), I think it'd be hard to deny that classes DON'T exist in my language. They do, just a hacky version... but with future updates on metadatas, it'll be fineeeee, especially in my next implementation of this language, either in C again or in Rust once I come around to learning it.

Anyways, time to test my code! Or maybe go on a walk. 

### 16:03
I'm back from my walk. I thought of a couple of bugs in my code. Going to fix them and continue development until dinner, 5:30.

### 17:39
Okidokie, after a little while, I've managed to get classes working. The _init constructors now work. I haven't tested them in depth, but I will after dinner!

### 19:38
I forgot to update the TODO again, but now you can chang ethe value of objects in classes outside of the constructors now. I achieved that by passing the address of the object directly into the side register rather than making a copy.

### 20:32
THE FIRST FULLY FUNCTIONING VERSION OF MICRO IS HERE!!!!!!!!! ITS MICRO'S BIRTHDAY!!! Happy birthday, MICRO.

## 13/12/24
### 14:59
Here is a clear TODO on what there actually is todo:

- Inheritence

- Dynamic list resizing

- Passing classes into functions

I think those are the main ones.

Beginning development.

### 16:09
I fixed a bug where the scanner would miss out numbers-chars in a float.

I implemented inheritence.

You can't pass classes into functions, but they are global and don't need to be directly passed. There are also ways around it with lists, strangely.

Dynamic list resizing will come along with built-in C functions, once I get packages working...

Pretty okay progress!

### 16:44
I was just updated the README, stating how to use the language. In doing so, though, I just remembered that I forgot to implement OR and AND statements... I'll do it later xD It'll literally take about 3 minutes. It's a very simple and easy implemenetation. Probably 10 lines of code...

## 14/12/26
### 15:02
I forgot to update my TODO because the problems I were facing were really bad... My compiler was making mistakes, like saying CALL twice... jumps weren't working (my idea of the global variable was pretty dumb, to be fair), and my VM just wasn't really doing its job.

Anyways, after 5 hours, yes, 5 hours of sitting and staring at a screen, 3 hours last night and 2 today, I managed to fix it.

The problem? I was trying to convert a string directly to an integer, rather than using atoi... yep! However, though that was quite annoying, because I was digging through all my files and whatnot, I patched a lot of other bugs before they ever came up in the VM! So that's not too bad. Anyways, it should be far more robust now... 

### 17:30
After going on a walk and then sitting down for the past hour to two hours, I've added in inverse operations, not-equal-tos, and a more robust system for conditions! Some other small bugs patched too.

## 15/12/26
### 13:01
I leave to go home for Christmas in 2 days. Pretty excited.

Next thing to code, however, is an error catcher! Because, atm, if you mistype and get some syntax wrong, it wont tell you. Which is generally not great for a language!

Continuing development.

### 14:13
I need to study for my test tomorrow, so I'm going to make sure I know everything. However, I have implemented the first (technically second) error catching system; it will only tell you whenever theres a wrong token after an indetifier.

## 16/12/26
### 15:40
I could've sworn I made a log earlier... Well, anyways, I got my cybersecurity test done and finished, and for the past 2 hours, yes 2 hours, I redesigned the scanner so that its simplier and will work with line numbers muchhhh better. But still, I could've sworn I wrote here earlier today... Idk, maybe I didn't save it... I did close my terminal by accident once. Who knows.

### 17:30
It probably took a bit longer than it should've, but now, on errors, it draws a little arrow across to specifically where the syntax mistake was made.

I'm yet to properly test it out, but if it's working then my error catching system will at least look helpful!

## 17/12/26
### 14:17
Gave a presentation this morning. Honestly, it went pretty alright. And tomorrow I go back home for christmas, which is pretty cool.

I also fixed the error reporting function (raise). It has a little arrow thing which points to the specific token causing the error and it highlights that token as red. It also provides a line number.

Over the holidays and at home, due to noise maybe and whatnot, I'm probably not going to get lots of coding done. I will, however, continue with the fairly straightforward error catching. It's pretty important and quite mundane, but it has to be done sooner or later...

I will also be changing how the VM stores values; instead of using arenas, it'll just use malloc. The rest of the code -- the scanner, parser and compiler -- will all still use arenas because they're faster and more reliable. But continuing to use arenas for the VM is a bad idea; I can't delete variables off of memory... so it's basically impossible to manage memory, and the program will eventually eat up loads and loads of memory which obviously isn't good. So that'll be a change coming.

Another development will be the addition of DEL: a new bytecode command! It'll just delete a specified variable from memory. I'll have something run through the bytecode (or, better yet, run through the bytecode as the bytecode is being generated) and slip into it some DEL commands whenever a variable is no longer being used. If a = 5 is at the top of the program, its called 100 lines later, and then never used again, we can slip in a DEL right after its last use. Though, we need to be carful of loops, so it'll only insert a DEL command in the main global scope. It won't insert any inside of loops, so it'll wait until scopes like that are ended. Same for if-statements too, tbh. Imagine you have an if and else statement. If 'a' is last used inside that if but not the else, and you insert a DEL command inside the if-scope, then if that code never enters the if and goes straight into the else, that 'a' will never get deleted. So it must be outside both of those scopes too. 

