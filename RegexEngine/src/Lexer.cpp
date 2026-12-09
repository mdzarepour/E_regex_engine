#include <string>
#include <vector>
#include <optional>
#include <iostream>
#include <exception>

#include "Token.cpp"

class Lexer
{
	std::string pattern;
	int position = 0;
	int length = 0 ;

public:
	explicit Lexer(std::string p):
		pattern(std::move(p)), length(static_cast<int>(pattern.size())) {}

	std::optional<char> _getCurrentChar()
	{
		if(position >= length)
		{
			return std::nullopt;
		}
		return pattern[position];
	};

	std::optional<char> _lookForward()
	{
		std::optional<char> currentChar = _getCurrentChar();
		++position;
		return currentChar;
	};

	std::optional<Token> _handleSlash()
	{
		int startPosition = position;
		_lookForward();
		std::optional<char> nextChar = _getCurrentChar();

		if (!nextChar.has_value()) {
			throw std::runtime_error("pattern can not end with slash at position" + std::to_string(startPosition));
		}
		const std::pair<char, TokenType> possibleChars[] = 
		{
			{'d', Digit},
			{'D', NonDigit},
			{'w', Word},
			{'W', NonWord},
			{'s', WhiteSpace},
			{'S', NonWhiteSpace},
			{'b', WordBoundary},
			{'B', NonWordBoundary},
			{'n', Character},
			{'t', Character},
			{'r', Character},
		};
		for(int i = 0 ; i < sizeof(possibleChars) ; i++)
		{
			if (possibleChars[i].first == nextChar)
			{
				_lookForward();
				return Token(possibleChars[i].second, "\\" + possibleChars[i].first, startPosition);
			}
			if(isdigit(*nextChar))
			{
				std::string digit = "";
				while (nextChar.has_value() && isdigit(*nextChar))
				{
					digit += *_lookForward();
				}
				_lookForward();
				return Token(Digit, digit, startPosition);
			}
			return Token(Character, std::string(1,*nextChar), startPosition);
		}
		
	}

	std::optional<Token> _handleGroupStart()
	{
		int startPosition = position;
		_lookForward();
		std::optional<char> nextChar = _getCurrentChar();

		const std::pair<std::string, TokenType> possibleModifiersAfterQuestionMark[3] =
		{
			{"(?:", NonCapturing},
			{"(?=", LookAheadPositive},
			{"(?!", LookAheadNegativr},
		};
		if (nextChar == '?') 
		{
			_lookForward();
			char nextCharAfterQuestionMark = *_getCurrentChar();

			for(int i = 0 ; i < sizeof(possibleModifiersAfterQuestionMark) ; i++)
			{
				if(std::string(1,nextCharAfterQuestionMark) == possibleModifiersAfterQuestionMark[i].first)
				{
					return Token(possibleModifiersAfterQuestionMark[i].second, possibleModifiersAfterQuestionMark[i].first, startPosition);
				}
			}
			if (nextCharAfterQuestionMark == '<')
			{
				_lookForward();
				char lookChar = *_getCurrentChar();
				switch (lookChar)
				{
				case '=':
					return Token(LookBehindNegative, "(?<=", startPosition);
				case '!':
					return Token(LookBehindPositiver, "(?<!", startPosition);
				default:
					throw _EXCEPTION_("invalid group syntax in position" + startPosition);
				}
			}
		}
		else
		{
			return Token(LeftParenthesis, "(", startPosition);
		}
	}

	std::vector<Token> tokenize()
	{
		std::vector<Token> tokens;
		while (position < length)
		{
			int startPosition = position;
			std::optional<char> currentChar = _getCurrentChar();
			if(currentChar == '\\')
			{
				std::optional<Token> token = _handleSlash();
				if(token.has_value())
				{
					tokens.push_back(*token);
					continue;
				}
			}
			else if(currentChar == '*')
			{
				tokens.push_back(Token(Star, std::string(1, *currentChar), startPosition));
				_lookForward();
			}
			else if(currentChar == '+')
			{
				tokens.push_back(Token(Plus, std::string(1, *currentChar), startPosition));
				_lookForward();
			}
			else if(currentChar == '?')
			{
				tokens.push_back(Token(Question, std::string(1, *currentChar), startPosition));
				_lookForward();
			}
			else if(currentChar == '{')
			{
				tokens.push_back(Token(LeftBrace, std::string(1, *currentChar), startPosition));
				_lookForward();
			}
			else if(currentChar == '}')
			{
				tokens.push_back(Token(RightBrace, std::string(1, *currentChar), startPosition));
				_lookForward();
			}
			else if(currentChar == ',')
			{
				tokens.push_back(Token(Comma, std::string(1, *currentChar), startPosition));
				_lookForward();
			}
			else if(currentChar == '|')
			{
				tokens.push_back(Token(Pipe, std::string(1, *currentChar), startPosition));
				_lookForward();
			}
			else if(currentChar == '(')
			{
				Token groupToken = *_handleGroupStart();
				tokens.push_back(groupToken);
			}
			else if(currentChar == ')')
			{
				tokens.push_back(Token(RightParantheses, std::string(1, *currentChar), startPosition));
				_lookForward();
			}
			else if(currentChar == '[')
			{
				tokens.push_back(Token(LeftBracket, std::string(1, *currentChar), startPosition));
				_lookForward();
			}
			else if(currentChar == ']')
			{
				tokens.push_back(Token(RightBracket, std::string(1, *currentChar), startPosition));
				_lookForward();
			}
			else if(currentChar == '^')
			{
				tokens.push_back(Token(Caret, std::string(1, *currentChar), startPosition));
				_lookForward();
			}
			else if(currentChar == '?')
			{
				tokens.push_back(Token(Dollar, std::string(1, *currentChar), startPosition));
				_lookForward();
			}
			else if(currentChar == '.')
			{
				tokens.push_back(Token(Dot, std::string(1, *currentChar), startPosition));
				_lookForward();
			}
			else if(currentChar == '-')
			{
				tokens.push_back(Token(Dash, std::string(1, *currentChar), startPosition));
				_lookForward();
			}
			else
			{
				tokens.push_back(Token(Character, std::string(1, *currentChar), startPosition));
				_lookForward();
			}
		};
		tokens.push_back(Token(EndOfFile, std::nullopt, position));
		return tokens;
	};
};