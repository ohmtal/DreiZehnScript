# Examples

## Hello World
```
-- -----------------------------------------------------------------------------
-- DreiZehn Script: examples/helloworld.13
-- -----------------------------------------------------------------------------
import Core
import String # for str::format

-- famous hello world
print "1. Hello World!"

-- with string variable example:
str1 = "2. Hello"
str2 = "World"
str  = str1 .. " " .. str2 .. "!"
print str

str   = "2.1"
str  .= " "
str  .= "Hello"
str  .= " "
str  .= "World"
str  .= "!"
print str

-- with str::concat
print (str::concat  3 ". " "Hello" " " "World" "!")

-- with str::format
print (str::format "%d. %s %s!" 4 "Hello" "World")

-- mixed vector, printraw and foreach
vec = Vector::new 5 ". " "Hello" " " "World" "!"
forEach part vec
    printraw part
end
printraw "\n"
vec = 0 # release

-- ord chr vec ...
str = "6. Hello World!"
vec = Vector::new
len = str::strlen str
forRange i len
    vec->push (str::ord str i)
end
forEach ascii vec
    printraw (str::chr ascii)
end
printraw "\n"

-- rot DreiZehn
printraw "rot13 hex: "
vec[0] = str::ord "7" 0
forEach ascii vec
    if ascii >= 65 and ascii <= 90
        c = ((ascii - 65 + 13) % 26) + 65
        printraw (str::format "0x%X " c)
    elif ascii >= 97 and ascii <= 122
        c = ((ascii - 97 + 13) % 26) + 97
        printraw (str::format "0x%X " c)
    else
        printraw (str::format "0x%X " ascii)
    end
end
printraw "\n"

vec = 0 # release
```

## FizzBuzz  

```
// -----------------------------------------------------------------------------
// DreiZehn examples/fizzbuzz.13
// -----------------------------------------------------------------------------
import Core

// -----------------------------------------------------------------------------
// Example with script functions:
// -----------------------------------------------------------------------------
// FizzBuzz while - well formed
function doWhile()
    i = 1
    while i <= 100
        if i % 15 == 0
            printraw("FizzBuzz ")
        elif i % 3 == 0
            printraw("Fizz ")
        elif i % 5 == 0
            printraw("Buzz ")
        else
            printraw(i," ")
        end
        i++
    end
    printraw("\n")
end
// -----------------------------------------------------------------------------
// FizzBuzz for - well formed
function doFor()
    for i 1 100
        if i % 15 == 0
            printraw("FizzBuzz ")
        elif i % 3 == 0
            printraw("Fizz ")
        elif i % 5 == 0
            printraw("Buzz ")
        else
            printraw(i, " ")
        end
    end
    printraw("\n")
end
// -----------------------------------------------------------------------------
// FizzBuzz for - short written using ';' and 'end' alias ';;'
// writing all to a string with '..' concat
function doForShort()
    result = ""
    for i 1 100
        if   (i % 15 == 0) result = result .. "FizzBuzz "
        elif (i % 3 == 0)  result = result .. "Fizz "
        elif (i % 5 == 0)  result = result .. "Buzz "
        else result = result .. i .. " ";;
    ;;
    print(result)
;;
// -----------------------------------------------------------------------------
// Example with methods:
// -----------------------------------------------------------------------------
function FizzBuzz::get(this, iter)
    if   (iter % 15 == 0) return "FizzBuzz"
    elif (iter % 3 == 0)  return "Fizz"
    elif (iter % 5 == 0)  return "Buzz"
    else return iter
    end
end

function FizzBuzz::run(this)
    for(i, 1, 100)
        if ( i > 1 )
            printraw " "
        end
        printraw(this->get(i));
    end
    printraw("\n")
end
// -----------------------------------------------------------------------------
// Main
// -----------------------------------------------------------------------------
doWhile()
print("---------------")
doFor()
print("---------------")
doForShort()
print("---------------")
fizzObj = Object::new()
fizzObj->setClassName("FizzBuzz")
fizzObj->run()

```

## Fibonacci  

This is not the fastest way to calculate a fibonacci. It shows recursive calls.

```
-- -----------------------------------------------------------------------------
-- DreiZehn Script examples/fibonacci.13
-- -----------------------------------------------------------------------------
import Core

-- calculate fibonacci n number
function fib(n)                               # define a user function with parameter 'n'
    if n <= 1; return n;;               # 2 statements separated by ';' using ';;' as 'end' alias
    return fib(n - 1) + fib(n - 2)      # recursive function call. Brackets encapsulate the parameter scope
end

forRange i 14                           # forRange counts 'i' from 0 to 13, it does 14 loops
    print("Fib", i, "=", fib(i))
end

```

### 99 Bottles of Beer

```
-- -----------------------------------------------------------------------------
-- DreiZehn examples/99Bottles.13
-- -----------------------------------------------------------------------------

-- we count from 99 down to 1
for i 99 1
    if i > 2
        -- print: simply write all parameters you want to print separated by a blank.
        --   Only if you want to print a function call you need to
        --   encapsulate the parameter scope by brackets like (myvec->at 0).
        --   Don't care about if it's float or int or string. DreiZehn does the
        --   convert for you.
        --   Note: If you add an object to print, it print the pointer number and type.
        --
        -- demonstrating '\' usage for multiple lines in one statement
        
        print i  "bottles of beer on the wall,"  i  "bottles of beer." \
                 "\nTake one down and pass it around,"  i - 1 \
                 "bottles of beer on the wall.\n";
    elif i == 2
        print "Two bottles of beer on the wall, Two bottles of beer." \
            "\nTake one down and pass it around, One bottle of beer on the wall.\n";
    else
        print "One bottle of beer on the wall, One bottles of beer." \
            "\nTake one down and pass it around, No bottles of beer on the wall.\n";
    end
end

print  "No more bottles of beer on the wall, no more bottles of beer." \
       "\nGo to the store and buy some more. 99 bottles of beer on the wall.\n";
```

## Array Example

```
-- -----------------------------------------------------------------------------
-- DreiZehn examples/array.13
-- -----------------------------------------------------------------------------

function Array::Tree(this, depth)
    forRange i this->count
        if getType(this[i]) == type::object && this[i]->getType() == TypeArray
            forRange d depth; printraw("│  ");;
            print("├──┬", this->key(i))
            this[i]->Tree(depth + 1)
        else
            forRange d depth; printraw( "│  " );;

            if i == this->count() - 1
                printraw("└── ")
            else
                printraw("├── ")
            end

            print (this->key(i), "=>", this->value(i))
        end
    end
end


print("*** Array Example ***")
a = Array::new("x"=>10, "name"=>"hello")
a["adress"] = Array::new("street" => "Elmstreet", "zip" => 12345)
a->Tree(0)

print("\n ----- Nativ Tree -----")
a->tree()

```

## Vector Example with Lambda

```
-- -----------------------------------------------------------------------------
-- DreiZehn Script: examples/vector.13
-- -----------------------------------------------------------------------------
print " ----------- Vector -----------"
print "   ------- basic --------"
print "empty with curly:" vec = {};
print "empty with square:" vec = [];
print "vec push:(1)" vec->push(1);
print "vec pop (1)" vec->pop();
print "vec size (0)" vec->size();
print "fill with 10x10" vec->fill(10,10);
print "---- \nBAD USAGE: foreach with pop!:"; forEach(n,vec) vec->pop();;print vec "\n----"
printraw "popall: > "; while(vec->size() > 0) printraw(vec->pop()," ");;print "<"
print "fill with 3 x Object" vec->fill(3,Object::new);
print "0==" vec->at(0) "1==" vec->get(1) "2==" vec[2]
print "invalid with warning==" vec[3]
print "front:" vec->front() "back:" vec->back()
print "shift" vec->shift();
print "set x at 0 is " vec->set(0,"x");
print "append abc ==" vec->append("a","b","c")
print "clear=" vec->clear();
print "   ------- lambda --------"
print "fill with 3 x randomf: " vec->fill(3,fn()=>math::randomf)
print "return map *10 as int and assign:" vec = vec->map(fn(value)=>int::cast(value * 10.0))
print "filter >=5:" vec->filter(fn(value) => value >=5)
print "find first < 5:" vec->find(fn(value) => value < 5)
print "are some < 5 ?" vec->some(fn(value) => value < 5)
print "is every < 10 ?" vec->every(fn(value) => value < 10)
print "reduce to sum:" vec->reduce(fn(accu,cur) => accu+cur)
```
