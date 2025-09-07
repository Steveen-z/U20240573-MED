#include <iostream>
#include <vector>
#include <list>
#include <string>
#include <algorithm>
#include <limits>
using namespace std;


//Nombre: Steveen Antonio Portillo Gomez
//Carnet: 20240573
//Autoevaluacion: 10


int pedirNumeroPositivo(string mensaje)
{
    int valor;
    cout << mensaje;
    cin >> valor;

    while (cin.fail() || valor < 0)
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Entrada invalida. Ingrese un numero positivo: ";
        cin >> valor;
    }
    return valor;
}

int main()
{
    vector<float> temperaturas;
    list<string> equipos;
    int option;
    int NumeroDeDias = 0;

    cout << "Bienvenido al programa de registro de temperaturas y equipos" << endl;

    do
    {
        cout << "\nMenu:";
        cout << "\n1. Registrar temperatura";
        cout << "\n2. Buscar temperatura";
        cout << "\n3. Mostrar temperaturas";
        cout << "\n4. Configuracion de equipos";
        cout << "\n5. Salir";

        option = pedirNumeroPositivo("\nSeleccione una opcion (1-5): ");

        switch (option)
        {
        case 1:
        {
            NumeroDeDias = pedirNumeroPositivo("Ingrese el numero de dias a registrar: ");
            for (int i = 0; i < NumeroDeDias; ++i)
            {
                float temp;
                cout << "Ingrese la temperatura por dia: ";
                cin >> temp;

                while (cin.fail())
                {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cout << "Error ingrese un numero valido: ";
                    cin >> temp;
                }

                temperaturas.push_back(temp);
            }
            cout << "temperaturas registradas exitosamente." << endl;
            break;
        }
        case 2:
        {
            float temperaturaBUSCAR;
            cout << "Ingrese la temperatura a buscar: ";
            cin >> temperaturaBUSCAR;

            while (cin.fail()) 
            {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Entrada invalida \ningrese una temperatura valida: ";
                cin >> temperaturaBUSCAR;
            }

            auto it = find(temperaturas.begin(), temperaturas.end(), temperaturaBUSCAR);
            if (it != temperaturas.end())
            {
                cout << "La temperatura " << temperaturaBUSCAR << " esta registrada." << endl;
            }
            else
            {
                cout << "La temperatura " << temperaturaBUSCAR << " no se encuentra registrada." << endl;
            }

            break;
        }
        case 3:
        {
            if (temperaturas.empty())
            {
                cout << "No hay temperaturas registradas." << endl;
            }
            else
            {
                int opcionMostrar;
                cout << "\nOpciones\n 1. Orden de registro\n 2. Ordenadas de menor a mayor\n 3. atras\n";
                cout << "Seleccione una opcion: ";
                cin >> opcionMostrar;

                while (cin.fail() || (opcionMostrar != 1 && opcionMostrar != 2 && opcionMostrar != 3 && opcionMostrar != 4))
                {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cout << "Seleccione un numero valido entre 1 y 4: ";
                    cin >> opcionMostrar;
                }

                if (opcionMostrar == 1)
                {
                    float *ptr = temperaturas.data(); 
                    float suma = 0;

                    cout << "\nTemperaturas por dia registrado\n";
                    for (int i = 0; i < temperaturas.size(); i++)
                    {
                        cout << "Dia " << (i + 1) << ": " << *(ptr + i) << endl;
                        suma += *(ptr + i);
                    }

                    float promedio = suma / temperaturas.size();
                    cout << "Temperatura promedio: " << promedio << " grados celcius\n";
                }
                else if (opcionMostrar == 2)
                {
                    sort(temperaturas.begin(), temperaturas.end());

                    cout << "\nTemperaturas ordenadas (menor a mayor):\n";
                    for (float t : temperaturas)
                    {
                        cout << t << " ";
                    }
                    cout << endl;
                }
                else if (opcionMostrar == 3)
                {
                }
            }
            break;
        }
        case 4:
        {

            int opcionMostrar;
            cout << "\nConfiguracion de equipos\n";
            cout << "Menu: \n 1. Agregar equipo \n 2. Mostrar equipos\n 3. Buscar equipo\n 4. Eliminar equopo\n 5. Atras\n";
            cout << "Seleccione una opcion: ";
            cin >> opcionMostrar;

            while (cin.fail() || (opcionMostrar != 1 && opcionMostrar != 2 && opcionMostrar != 3 && opcionMostrar != 4 && opcionMostrar != 5))
            {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Seleccione un numero valido entre 1 y 3: ";
                cin >> opcionMostrar;
            }

            if (opcionMostrar == 1)
            {
                string equipo;
                cout << "Ingrese el nombre del equipo a registrar: ";
                cin >> equipo;
                if (find(equipos.begin(), equipos.end(), equipo) == equipos.end())
                {
                    equipos.push_back(equipo);
                    cout << "Equipo " << equipo << " registrado exitosamente." << endl;
                }
                else
                {
                    cout << "El equipo " << equipo << " ya esta registrado." << endl;
                }
            }
            else if (opcionMostrar == 2)
            {
                if (equipos.empty())
                {
                    cout << "No hay equipos registrados." << endl;
                }
                else
                {
                    cout << "\nEquipos registrados:\n";
                    for (const string &eq : equipos)
                    {
                        cout << eq << endl;
                    }
                }
            }
            else if (opcionMostrar == 3)
            {
                string equipoBuscar;
                cout << "Ingrese el nombre del equipo a buscar: ";
                cin >> equipoBuscar;
                auto it = find(equipos.begin(), equipos.end(), equipoBuscar);
                if (it != equipos.end())
                {
                    cout << "El equipo " << equipoBuscar << " esta registrado." << endl;
                }
                else
                {
                    cout << "El equipo " << equipoBuscar << " no se encuentra registrado." << endl;
                }
            }
            else if (opcionMostrar == 4)
            {
                string equipoEliminar;
                cout << "Ingrese el nombre del equipo a eliminar: ";
                cin >> equipoEliminar;
                auto it = find(equipos.begin(), equipos.end(), equipoEliminar);
                if (it != equipos.end())
                {
                    equipos.erase(it);
                    cout << "El equipo " << equipoEliminar << " ha sido eliminado." << endl;
                }
                else
                {
                    cout << "El equipo " << equipoEliminar << " no se encuentra registrado." << endl;
                }
            }
            else if (opcionMostrar == 5)
            {
            }

            break;
        }
        case 5:
        {
            cout << "Saliendo del programa. Hasta luego!" << endl;
            break;
        }
        default:
            cout << "Opcion invalida, intente de nuevo." << endl;
        }

    } while (option != 5);

    return 0;
}
