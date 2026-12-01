#pragma once

class clsCharacterInputValidation
{
private:

public:

	static char ReadACharacter(std::string Message ="\nEnter A Character: ");

	static char YesOrNo(std::string Message = "\nAre You Sure You Want To Perform This Operation{Y/N}: ");

	static char ReadMaleOrFemale(std:: string Message = "\nEnter Your Gender {F:Female / M:Male}: ");
};

