#include <string>
#include <optional>


enum TokenType
{
	Character,
	// *
	Star,
	// +
	Plus,
	// ?
	Question,
	// {
	LeftBrace,
	// }
	RightBrace,
	// ,
	Comma,
	// |
	Pipe,
	// (
	LeftParenthesis,
	// )
	RightParantheses,
	// [
	LeftBracket,
	// ]
	RightBracket,
	// ^
	Caret,
	// -
	Dash,
	// .
	Dot,
	// $
	Dollar,
	//
	BackSlash,
	// \d
	Digit,
	// \D
	NonDigit,
	// \w
	Word,
	// \W
	NonWord,
	// \s
	WhiteSpace,
	// \S
	NonWhiteSpace,
	// \b
	WordBoundary,
	// \B
	NonWordBoundary,
	// \1,2,3,4
	BackRefrence,
	// (?=
	LookAheadPositive,
	// (?! 
	LookAheadNegativr,
	// (?<=
	LookBehindPositiver,
	// (?<!
	LookBehindNegative,
	// (?:
	NonCapturing,
	EndOfFile,

};

struct Token
{
	TokenType type;
	std::optional<std::string> value;
	int position;

public:
	Token(TokenType t, std::optional<std::string> v, int p):
		type(t), value(std::move(v)), position(p){}
};