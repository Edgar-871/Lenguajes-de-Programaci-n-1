/******************************************************************************

Código que genera el RFC  de una persona 
Autor: Francisco Ortega Rivera 
Alumno: Edgar Antunez Morelos

*******************************************************************************/
#include <iostream>
#include <vector>
#include <string>

// Diccionario de palabras NO permitidas
const std::vector<std::string>palabrasProhibidas ={
    "PENE", "POPO", "PUTO"
};
//Verificar y modificar palabras prohibidas del Diccionario
std::string corregirRFC(const std::string& rfc) {
    for (const std::string& palabra : palabrasProhibidas) {
        if (rfc == palabra) {
            return rfc.substr (0, 3) + "X"; // Remplaza la última letra por ´X´
        }
    }
    return rfc;
}

//Función para obtener la primera vocal interna de una cadena
char obtenerPrimeraVocalInterna(const std::string& str) {
    for (size_t i = 1; i < str.length(); ++i) {
        char c = str[i];
        if (c == 'A' || c == 'E' || c == 'I' || c == 'O' || c == 'U')
        return c;
    }
    return 'x'; // Si no encuentra ninguna vocal interna, se usa una x
}

//Función principal para calcular el RFC 
std::string calcularRFC(const std::string& nombre, const std::string& apellidoPaterno, const std::string& apellidoMaterno, const std::string& fechaNacimiento) {
    
    //Sedeclara la variable en dónde guardaremos el RFC
    std::string rfc;
    
    //Se obtiene la letra inicial y la primera vocal interna del apellido apellido Paterno
    char letraInicial = apellidoPaterno[0];
    char primeraVocalInterna = obtenerPrimeraVocalInterna(apellidoPaterno);
    
    //Se obtiene la inicial del apellido materno o se usa una ´X' si no existe
    char inicialApellidoMaterno =(!apellidoMaterno.empty()) ?apellidoMaterno[0] : 'X';
    
    //Se obtiene la inicial del primer nombre o se usa una 'X' si no existe
    char inicialNombre = nombre[0];
    
    //Se obtiene los dos últimos digitos del año de fechaNacimiento
    std::string anio = fechaNacimiento.substr(2,2);
    
    //Se obtiene el mes y el dia de fechaNacimiento
    std::string mes =fechaNacimiento.substr(5, 2);
    std::string dia =fechaNacimiento.substr(8, 2);
    
    //Se construye el RFC sumando el texto de la información que se proporcionó
    rfc = letraInicial;
    rfc += primeraVocalInterna;
    rfc += inicialApellidoMaterno;
    rfc += inicialNombre;
    
    //Aqui se compara con la BD de palabras mal formadas y se sustituye  con la letra 'X'
    rfc = corregirRFC(rfc);
    
    // Si hay correción se continuá generando el rfc 
    rfc += anio;
    rfc += mes;
    rfc += dia;
    return rfc;
}

int main() {
    // Envia a consola los datos que requiere para solicitar nombre, apellido y fecha de fechaNacimiento
    std::string nombre, apellidoPaterno, apellidoMaterno, fechaNacimiento;
    std::cout << "Introduce tu nombre: ";
    std::getline(std::cin, nombre);
    std::cout << "Introduce tu apellido paterno: ";
    std::getline(std::cin, apellidoPaterno);
    std::cout << "Introduce tu apellido materno (Si no cuenta con apellido materno, presione Enter: ";
    std::getline(std::cin, apellidoMaterno);
    std::cout << "Introduce la fecha de nacimiento en el siguiente formato (YYYY-MM-DD): ";
    std::getline(std::cin, fechaNacimiento);
    std::string rfc = calcularRFC(nombre, apellidoPaterno, apellidoMaterno, fechaNacimiento);
    std::cout << "RFC: " << rfc << std::endl;
    
    return 0;
}