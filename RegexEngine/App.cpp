#include "Lexer.cpp"
#include <iostream>

int main(){
	Lexer lexer = Lexer("a\\d{1}(:fool|bar)?");
	lexer.tokenize();
	return 0;
}