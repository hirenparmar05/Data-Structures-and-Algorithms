//templates are instructions to the compiler on how to write code for you

//template language is another language in c++, template is not a c++ code

//

template<typename T> //study and memorize this // WILL BE ON FINAL
T doubleme(const T& x){ // works for any data type
    return x+x;
}

template<typename T> // everywhere I see T is substituted for data type
class Queue{
    T array; // instead of string or int, T will work for all
}

