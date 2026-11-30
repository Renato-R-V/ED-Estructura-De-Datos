/**
 * @file usodiccionario.cpp
 * @brief Programa de prueba del diccionario de claves y significados.
 * @author Renato Ramirez Vida
 */

#include <iostream>
#include "diccionario.h"



/**
 * @brief Escribe los registros del diccionario y sus significados.
 * @param os Flujo de salida.
 * @param D Diccionario que se escribe.
 * @return Referencia al flujo de salida.
 */
ostream & operator<<(ostream & os, const Diccionario<string,string> & D){
	  
	  Diccionario<string,string>::const_iterator it;
	  
	  for (it=D.begin(); it!=D.end(); ++it){
	  
		    list<string>::const_iterator it_s;
		    
		    os<<endl<<(*it).clave<<endl<<" informacion asociada:"<<endl;
		    for (it_s=(*it).info_asoci.begin();it_s!=(*it).info_asoci.end();++it_s){
			      os<<(*it_s)<<endl;
		    }
		    os<<"**************************************"<<endl;
	  }
	  
	  return os;
}

/**
 * @brief Lee un diccionario de claves y significados.
 * @details El primer número indica cuántas claves se van a leer. Cada
 *          registro contiene una clave, el número de significados y una
 *          línea por significado.
 * @param is Flujo de entrada.
 * @param[out] D Diccionario que recibe los registros.
 * @return Referencia al flujo de entrada.
 */

istream & operator >>(istream & is,Diccionario<string,string> &D){
	  int np;
	  is>>np;
	  is.ignore();//quitamos \n
	  Diccionario<string,string> Daux;
	  for (int i=0;i<np; i++){
		    string clave;

		    getline(is,clave); 
		    
		    int ns;
		    is>>ns; 
		    is.ignore();//quitamos \n
		    list<string>laux;
		    for (int j=0;j<ns; j++){
			      string s;
			      getline(is,s);
			      
			      // cout<<"Significado leido "<<s<<endl;
			      laux.insert(laux.end(),s);
		    }
		    Daux.Insertar(clave,laux);
		    
	  }
	  D=Daux;
	  return is;
}

/**
 * @brief Escribe por pantalla un significado por línea.
 * @param l Lista de significados.
 */
void EscribeSigni(const list<string>&l){		 
	  list<string>::const_iterator it_s;
	  
	  for (it_s=l.begin();it_s!=l.end();++it_s){
		    cout<<*it_s<<endl;
	  }
}	


/**
 * @brief Lee dos diccionarios y muestra sus operaciones y un intervalo de claves.
 * @details La entrada contiene los dos diccionarios seguidos de los dos
 *          límites del intervalo. Véase @c data/data_dicc_listas.txt.
 * @return Código de salida del programa.
 */
int main(){
	Diccionario<string,string> D1;
	Diccionario<string,string> D2;
	Diccionario<string,string> Union;
	Diccionario<string,string> Diferencia;
	Diccionario<string,string> Interseccion;
	Diccionario<string,string> Rango;
	string clave_1;
	string clave_2;
	Diccionario<string,string>::iterator it;

	cin >> D1;
	cout << D1;
	cin >> D2;
	cout << D2;
	
	Union = D1.union_d(D2);
	
	cout << "La union de D1 y D2 es: " << endl;
	cout << Union;
	
	Diferencia = D1.diferencia(D2);
	
	cout << "La diferencia D1-D2 es: " << endl;
	cout << Diferencia;
	
	Interseccion = D1.interseccion(D2);
	
	cout << "La interseccion D1 y D2 es: " << endl;
	cout << Interseccion;
	
	//cout << "Introduzca la primera clave del rango a buscar en el diccionario 1: ";
	cin >> clave_1;
	
	//cout << "Introduzca la ultima clave del rango a buscar en el diccionario 1: ";
	cin >> clave_2;
	
	Rango = D1.Devolver_rango(clave_1,clave_2);

	cout << "Las claves en ese rango son: " << endl;
	
	for(it = Rango.begin(); it!= Rango.end(); ++it)
		cout << (*it).clave << endl;
	
	/*string a;

	cout<<"Introduce una palabra"<<endl;
	cin>>a;

	list<string>l=D.getInfo_Asoc(a);

	if (l.size()>0)
		EscribeSigni(l);
	*/
}
