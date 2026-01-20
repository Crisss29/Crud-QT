#include <iostream>
#include <fstream> //Libreria necesaria para el manejo de archivos
using namespace std;

void registrarCliente(int id, string nombre){
	ofstream archivo("pelicula.txt",ios :: app);
	if (archivo.is_open()) {   
	
	cout<<"Ingrese el ID de la pelicula: ";
	cin>>id;
	cin.ignore();
	
	cout<<"Ingrese su nombre: ";
	getline(cin, nombre);

	    
	archivo<<id<<" | "<<nombre<<endl;
    archivo.close(); 
	    
	cout << "Informacion guardada con éxito."<<endl;
	} else {
	    cerr<< "Error: No se pudo abrir el archivo."<<endl;
	}
}

void actualizarCliente(){
	ifstream leer("pelicula.txt");
	string contenidoTotal = "";
	string linea, idBuscar;
	    bool encontrado = false;
	
	    cout << "Ingrese el ID de la pelicula a actualizar: ";
	    cin >> idBuscar;
	
	    if (leer.is_open()) {
	        while (getline(leer, linea)) {
	            // Buscamos si la línea empieza con el ID buscado
	            if (linea.substr(0, idBuscar.length()) == idBuscar && linea[idBuscar.length()] == ' ') {
	                encontrado = true;
	                string nuevoNombre;
	                cout << "Pelicula encontrada. Ingrese nuevo nombre: ";
	                cin.ignore();
	                getline(cin, nuevoNombre);
	                contenidoTotal += idBuscar + " | " + nuevoNombre + "\n";
	            } else {
	                contenidoTotal += linea + "\n";
	            }
	        }
	        leer.close();
	
	        if (encontrado) {
	            ofstream escribir("pelicula.txt"); // Sobrescribe el archivo
	            escribir << contenidoTotal;
	            escribir.close();
	            cout << "Registro actualizado correctamente.\n";
	        } else {
	            cout << "No se encontró el ID especificado.\n";
	        }
	    }
}

void eliminarPelicula() {
    ifstream leer("pelicula.txt");
    string contenidoTotal = "";
    string linea, idEliminar;
    bool encontrado = false;

    cout << "Ingrese el ID de la pelicula a eliminar: ";
    cin >> idEliminar;

    if (leer.is_open()) {
        while (getline(leer, linea)) {
            // Si NO es el ID que queremos borrar, lo guardamos en contenidoTotal
            if (linea.substr(0, idEliminar.length()) == idEliminar && linea[idEliminar.length()] == ' ') {
                encontrado = true;
            } else {
                contenidoTotal += linea + "\n";
            }
        }
        leer.close();

        ofstream escribir("pelicula.txt");
        escribir << contenidoTotal;
        escribir.close();

        if (encontrado) cout << "Pelicula eliminada.\n";
        else cout << "No se encontró el ID.\n";
    }
}

void mostraclientes(int id, string nombre){
	ifstream archivo("pelicula.txt");
	string linea;
	
	cout<<"Datos registrados en el archivo: "<<endl;
	while(getline(archivo,linea)){
		cout<<linea<<endl;
	}
	archivo.close();
	
}

int main() {
    ofstream archivo("cliente.txt",ios :: app);
    int id;
    string nombre;
    int opcion;
    
do{
	cout<<"--- CRUD PELICULAS ---\n";
	cout<<"1. Registrar Peliculas\n";
	cout<<"2. Actualizar Peliculas\n";
	cout<<"3. Mostrar Peliculas\n";
	cout<<"4. Eliminar Pelicula\n";
	cout<<"5. Salir\n";
	cout<<"Ingrese una opcion: ";
	cin>>opcion;
	switch (opcion) {
		case 1:
			registrarCliente(id, nombre);
			break;
		case 2:
			actualizarCliente();
			break;
		case 3:
			mostraclientes(id, nombre);
		case 4:
			eliminarPelicula();
		if(opcion == 5){
			cout<<"Saliendo del Menu ...."<<endl;
		}
		default:
			cout<<"Ingrese una opcion valida."<<endl;
			break;
	}
}while(opcion != 5);
    

    return 0;
}
