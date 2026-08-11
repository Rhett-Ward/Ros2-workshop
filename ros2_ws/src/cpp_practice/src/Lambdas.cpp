#include <iostream>
#include <functional>

/*
Lambdas are like mini functions
[which variables / functions to bring in scope] aka captures
(paramaters of the function)
{body}
[captures](params){body}
[captures]{body}
*/

double halver(int z){
    return (z/2);
}

int main(){
    int multiplier = 3;
    int stock = 12;

    auto add_to_stock = [stock](int y) {return y + stock;};
    auto triple = [multiplier](int x) { return x * multiplier;};
    std::cout <<"half of " << (halver(12) *2) <<" is : " << halver(12) << "\n";
    std :: cout << "Total stock is: " << add_to_stock(8) << "\n";
    std::cout << "triple(7) = " << triple(7) << "\n";
}