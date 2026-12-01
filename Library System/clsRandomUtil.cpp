#include"clsRandomUtil.h"

void clsRandomUtil::Srand()
{
	srand((unsigned)time(NULL));
}

short clsRandomUtil::GenerateARandomNumberInRange(short From, short To)
{
	return ((rand() % (To - From + 1)) + From);
}

char clsRandomUtil::GenerateARandomCharacter(clsCharacter::enCharacterType Char)
{
	if (Char == clsCharacter::enCharacterType::eMix)
		Char = clsCharacter::enCharacterType(clsRandomUtil::GenerateARandomNumberInRange(1, 4));

	switch (Char)
	{
	case clsCharacter::eCapital:
		return char(clsRandomUtil::GenerateARandomNumberInRange(65, 90));
	case clsCharacter::eSmall:
		return char(clsRandomUtil::GenerateARandomNumberInRange(97, 122));
	case clsCharacter::eDigit:
		return char(clsRandomUtil::GenerateARandomNumberInRange(48, 57));
	case clsCharacter::eSpecial:
		return char(clsRandomUtil::GenerateARandomNumberInRange(33, 47));

	default:
		return char(clsRandomUtil::GenerateARandomNumberInRange(33, 122));

	}
}

string clsRandomUtil::GenerateAWord(clsCharacter::enCharacterType Char, short Length)
{
	string Word = "";
	for (short i = 0; i < Length; i++)
	{
		Word += clsRandomUtil::GenerateARandomCharacter(Char);
	}
	return Word;

}