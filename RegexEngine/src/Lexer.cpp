
#include <string>
#include <vector>
#include <optional>
#include <iostream>
#include <exception>
#include <cctype>
#include <utility>

#include "Token.cpp"

class Lexer
{
	std::string pattern;
	int position = 0;
	int length = 0;

public:
	explicit Lexer(std::string p) :
		pattern(std::move(p)), length(static_cast<int>(pattern.size())) {}

	std::optional<char> _getCurrentChar()
	{
		if (position >= length)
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
			throw std::runtime_error("pattern can not end with slash at position " + std::to_string(startPosition));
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
		};

		for (int i = 0; i < std::size(possibleChars); i++)
		{
			if (possibleChars[i].first == *nextChar)
			{
				_lookForward();
				return Token(possibleChars[i].second, "\\" + std::string(1, *nextChar), startPosition);
			}
		}

		if (isdigit(static_cast<unsigned char>(*nextChar)))
		{
			std::string digit = "";
			while (nextChar.has_value() && isdigit(static_cast<unsigned char>(*nextChar)))
			{
				digit += *nextChar;
				_lookForward();
				nextChar = _getCurrentChar();
			}
			return Token(Digit, digit, startPosition);
		}
		_lookForward();

		switch (*nextChar)
		{
		case 'n':
			return Token(Character, "\n", startPosition);
		case 't':
			return Token(Character, "\t", startPosition);
		case 'r':
			return Token(Character, "\r", startPosition);
		default:
			return Token(Character, std::string(1, *nextChar), startPosition);
		}
	}

	std::optional<Token> _handleGroupStart()
	{
		int startPosition = position;
		_lookForward();
		std::optional<char> nextChar = _getCurrentChar();

		const std::pair<char, TokenType> possibleModifiersAfterQuestionMark[3] =
		{
			{':', NonCapturing},
			{'=', LookAheadPositive},
			{'!', LookAheadNegativr},
		};

		if (nextChar == '?')
		{
			_lookForward();
			nextChar = _getCurrentChar();
			
			for (int i = 0; i < std::size(possibleModifiersAfterQuestionMark); i++)
			{
				std::pair<char,TokenType> currentPair = possibleModifiersAfterQuestionMark[i];

				if (nextChar == currentPair.first)
				{
					_lookForward();
					return Token(currentPair.second, "(?" + std::string(1, currentPair.first), startPosition);
				}
			}

			if (nextChar == '<')
			{
				_lookForward();
				char lookChar = *_getCurrentChar();

				switch (lookChar)
				{
				case '=':
					_lookForward();
					return Token(LookBehindPositiver, "(?<=", startPosition);
				case '!':
					_lookForward();
					return Token(LookBehindNegative, "(?<!", startPosition);
				default:
					throw std::runtime_error("invalid group syntax in position " + std::to_string(startPosition));
				}
			}
			throw std::runtime_error("invalid group syntax in position " + std::to_string(startPosition));
		}
		else
		{
			return Token(LeftParenthesis, "(", startPosition);
		}
	}

	std::vector<Token> tokenize()
	{
		std::vector<Token> tokens;

		const std::pair<char, TokenType> possibleChars[] =
		{
			{'*', Star},
			{'+', Plus},
			{'?', Question},
			{'{', LeftBrace},
			{'}', RightBrace},
			{',', Comma},
			{'|', Pipe},
			{')', RightParantheses},
			{'[', LeftBracket},
			{']', RightBracket},
			{'^', Caret},
			{'$', Dollar},
			{'.', Dot},
			{'-', Dash}
		};

		while (position < length)
		{
			int startPosition = position;
			std::optional<char> currentChar = _getCurrentChar();

			if (currentChar == '\\')
			{
				std::optional<Token> token = _handleSlash();

				if (token.has_value())
				{
					tokens.push_back(*token);
					continue;
				}
			}
			else if (currentChar == '(')
			{
				Token groupToken = *_handleGroupStart();
				tokens.push_back(groupToken);
				continue;
			}

			bool isFound = false;

			for (int i = 0; i < std::size(possibleChars) ; i++)
			{
				if (currentChar == possibleChars[i].first)
				{
					tokens.push_back(Token(possibleChars[i].second, std::string(1, *currentChar), startPosition));
					_lookForward();
					isFound = true;
					break;
				}
			}
			if (isFound == true)
			{
				continue;
			}
			tokens.push_back(Token(Character, std::string(1, *currentChar), startPosition));
			_lookForward();
		};

		tokens.push_back(Token(EndOfFile, std::nullopt, position));
		return tokens;
	};
};
