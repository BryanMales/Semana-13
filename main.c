#include "funciones.h"

int main() {
    Vehiculo vehiculos[MAX_VEHICULOS];
    Cliente clientes[MAX_CLIENTES];
    Venta ventas[MAX_VENTAS];
    int numVehiculos = 0;
    int numClientes = 0;
    int numVentas = 0;

    cargarDatos(vehiculos, &numVehiculos, clientes, &numClientes, ventas, &numVentas);

    int opcion;
    do {
        printf("\nSistema de Gestion de Inventario y Clientes\n");
        printf("1. Registrar vehiculo\n");
        printf("2. Mostrar inventario\n");
        printf("3. Registrar cliente\n");
        printf("4. Buscar vehiculos\n");
        printf("5. Realizar venta\n");
        printf("6. Mostrar ventas realizadas\n");
        printf("7. Salir\n");
        do {
            printf("Opcion: ");
            char opcionStr[10];
            fgets(opcionStr, sizeof(opcionStr), stdin);
            opcionStr[strcspn(opcionStr, "\n")] = 0;
            if (strlen(opcionStr) == 0 || !validarNumero(opcionStr, &opcion)) {
                printf("Opcion invalida. Intente de nuevo.\n");
                opcion = -1;
            }
        } while (opcion < 1 || opcion > 7);

        switch (opcion) {
            case 1:
                registrarVehiculo(vehiculos, &numVehiculos);
                break;
            case 2:
                mostrarInventario(vehiculos, numVehiculos);
                break;
            case 3:
                registrarCliente(clientes, &numClientes);
                break;
            case 4:
                buscarVehiculos(vehiculos, numVehiculos);
                break;
            case 5:
                realizarVenta(vehiculos, &numVehiculos, clientes, numClientes, ventas, &numVentas);
                break;
            case 6:
                mostrarVentas(vehiculos, numVehiculos, clientes, numClientes, ventas, numVentas);
                break;
            case 7:
                guardarDatos(vehiculos, numVehiculos, clientes, numClientes, ventas, numVentas);
                printf("Datos guardados. Saliendo...\n");
                break;
            default:
                printf("Opcion invalida.\n");
        }
    } while (opcion != 7);

    return 0;
}