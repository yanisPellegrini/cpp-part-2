#ifndef SCALAR__HPP
#define SCALAR__HPP

class ScalarConverter {
private:
    ScalarConverter();
    ScalarConverter(const ScalarConverter&);
    ScalarConverter& operator=(const ScalarConverter&);
    ~ScalarConverter();
public:
    static void convert(const std::string& literal);
};

#endif
