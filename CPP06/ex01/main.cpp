#include <iostream>
#include "Serializer.hpp"
#include "Data.hpp"

int main()
{
	Data data;
	data.name = "forty-two";
	data.value = 42;
	data.ratio = 4.2;

	Data *original = &data;
	uintptr_t raw = Serializer::serialize(original);
	Data *back = Serializer::deserialize(raw);

	std::cout << "original ptr : " << original << std::endl;
	std::cout << "raw (uintptr): " << raw << std::endl;
	std::cout << "back ptr     : " << back << std::endl;

	if (back == original)
		std::cout << "OK: pointers are equal" << std::endl;
	else
		std::cout << "KO: pointers differ" << std::endl;

	std::cout << "back->name  = " << back->name << std::endl;
	std::cout << "back->value = " << back->value << std::endl;
	std::cout << "back->ratio = " << back->ratio << std::endl;
	return 0;
}
