#include "funciones.h"

// Funciones de validación
int validarTexto(const char *str) {
    for (int i = 0; str[i] != '\0'; i++) {
        if (isdigit(str[i])) {
            return 0; // Contiene número
        }
    }
    return 1;
}
int validarNumero(const char *str, int *valor) {
    char *endptr;
    *valor = strtol(str, &endptr, 10);
    if (*endptr != '\0' && *endptr != '\n') {
        return 0; // No es número
    }
    return 1;
}
int validarFlotante(const char *str, float *valor) {
    char *endptr;
    *valor = strtof(str, &endptr);
    if (*endptr != '\0' && *endptr != '\n') {
        return 0; // No es flotante
    }
    return 1;
}
void limpiarBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}
// Funciones de carga y guardado
void cargarDatos(Vehiculo vehiculos[], int *numVehiculos, Cliente clientes[], int *numClientes, Venta ventas[], int *numVentas) {
    FILE *file;
    char line[256];
    // Cargar vehículos
    file = fopen("vehiculos.txt", "r");
    if (file) {
        while (fgets(line, sizeof(line), file) && *numVehiculos < MAX_VEHICULOS) {
            sscanf(line, "%d,%49[^,],%49[^,],%49[^,],%9[^,],%f,%d,%d",
                   &vehiculos[*numVehiculos].id,
                   vehiculos[*numVehiculos].tipo,
                   vehiculos[*numVehiculos].marca,
                   vehiculos[*numVehiculos].modelo,
                   vehiculos[*numVehiculos].estado,
                   &vehiculos[*numVehiculos].precio,
                   &vehiculos[*numVehiculos].anio,
                   &vehiculos[*numVehiculos].vendido);
            (*numVehiculos)++;
        }
        fclose(file);
        printf("Cargados %d vehiculos desde archivo.\n", *numVehiculos);
    } else {
        printf("No se pudo abrir vehiculos.txt o no existe.\n");
    }
    // Cargar clientes
    file = fopen("clientes.txt", "r");
    if (file) {
        while (fgets(line, sizeof(line), file) && *numClientes < MAX_CLIENTES) {
            sscanf(line, "%d,%99[^,],%d",
                   &clientes[*numClientes].id,
                   clientes[*numClientes].nombre,
                   &clientes[*numClientes].edad);
            (*numClientes)++;
        }
        fclose(file);
        printf("Cargados %d clientes desde archivo.\n", *numClientes);
    } else {
        printf("No se pudo abrir clientes.txt o no existe.\n");
    }
    // Cargar ventas
    file = fopen("ventas.txt", "r");
    if (file) {
        while (fgets(line, sizeof(line), file) && *numVentas < MAX_VENTAS) {
            sscanf(line, "%d,%d,%d,%19[^,\n]",
                   &ventas[*numVentas].id,
                   &ventas[*numVentas].id_vehiculo,
                   &ventas[*numVentas].id_cliente,
                   ventas[*numVentas].fecha);
            (*numVentas)++;
        }
        fclose(file);
        printf("Cargadas %d ventas desde archivo.\n", *numVentas);
    } else {
        printf("No se pudo abrir ventas.txt o no existe.\n");
    }
}
void guardarDatos(Vehiculo vehiculos[], int numVehiculos, Cliente clientes[], int numClientes, Venta ventas[], int numVentas) {
    FILE *file;

    // Guardar vehículos
    file = fopen("vehiculos.txt", "w");
    if (file) {
        for (int i = 0; i < numVehiculos; i++) {
            fprintf(file, "%d,%s,%s,%s,%s,%.2f,%d,%d\n",
                    vehiculos[i].id,
                    vehiculos[i].tipo,
                    vehiculos[i].marca,
                    vehiculos[i].modelo,
                    vehiculos[i].estado,
                    vehiculos[i].precio,
                    vehiculos[i].anio,
                    vehiculos[i].vendido);
        }
        fclose(file);
    }
    // Guardar clientes
    file = fopen("clientes.txt", "w");
    if (file) {
        for (int i = 0; i < numClientes; i++) {
            fprintf(file, "%d,%s,%d\n",
                    clientes[i].id,
                    clientes[i].nombre,
                    clientes[i].edad);
        }
        fclose(file);
    }
    // Guardar ventas
    file = fopen("ventas.txt", "w");
    if (file) {
        for (int i = 0; i < numVentas; i++) {
            fprintf(file, "%d,%d,%d,%s\n",
                    ventas[i].id,
                    ventas[i].id_vehiculo,
                    ventas[i].id_cliente,
                    ventas[i].fecha);
        }
        fclose(file);
    }
}
// Funciones de registro
void registrarVehiculo(Vehiculo vehiculos[], int *numVehiculos) {
    if (*numVehiculos >= MAX_VEHICULOS) {
        printf("Inventario lleno.\n");
        return;
    }
    Vehiculo v;
    v.id = *numVehiculos + 1; // ID simple
    v.vendido = 0;

    do {
        printf("Tipo de vehiculo: ");
        fgets(v.tipo, sizeof(v.tipo), stdin);
        v.tipo[strcspn(v.tipo, "\n")] = 0;
        if (strlen(v.tipo) == 0 || !validarTexto(v.tipo)) {
            printf("Tipo invalido o vacio. Intente de nuevo.\n");
        }
    } while (strlen(v.tipo) == 0 || !validarTexto(v.tipo));

    do {
        printf("Marca: ");
        fgets(v.marca, sizeof(v.marca), stdin);
        v.marca[strcspn(v.marca, "\n")] = 0;
        if (strlen(v.marca) == 0 || !validarTexto(v.marca)) {
            printf("Marca invalida o vacia. Intente de nuevo.\n");
        }
    } while (strlen(v.marca) == 0 || !validarTexto(v.marca));

    do {
        printf("Modelo: ");
        fgets(v.modelo, sizeof(v.modelo), stdin);
        v.modelo[strcspn(v.modelo, "\n")] = 0;
        if (strlen(v.modelo) == 0 || !validarTexto(v.modelo)) {
            printf("Modelo invalido o vacio. Intente de nuevo.\n");
        }
    } while (strlen(v.modelo) == 0 || !validarTexto(v.modelo));

    do {
        printf("Estado (nuevo/usado): ");
        fgets(v.estado, sizeof(v.estado), stdin);
        v.estado[strcspn(v.estado, "\n")] = 0;
        if (strlen(v.estado) == 0 || (strcmp(v.estado, "nuevo") != 0 && strcmp(v.estado, "usado") != 0)) {
            printf("Estado invalido o vacio. Debe ser 'nuevo' o 'usado'. Intente de nuevo.\n");
        }
    } while (strlen(v.estado) == 0 || (strcmp(v.estado, "nuevo") != 0 && strcmp(v.estado, "usado") != 0));

    char precioStr[20];
    do {
        printf("Precio: ");
        fgets(precioStr, sizeof(precioStr), stdin);
        precioStr[strcspn(precioStr, "\n")] = 0;
        if (strlen(precioStr) == 0 || !validarFlotante(precioStr, &v.precio) || v.precio < 0) {
            printf("Precio invalido o vacio. Debe ser un numero positivo. Intente de nuevo.\n");
        }
    } while (strlen(precioStr) == 0 || !validarFlotante(precioStr, &v.precio) || v.precio < 0);

    char anioStr[10];
    do {
        printf("Anio: ");
        fgets(anioStr, sizeof(anioStr), stdin);
        anioStr[strcspn(anioStr, "\n")] = 0;
        if (strlen(anioStr) == 0 || !validarNumero(anioStr, &v.anio) || v.anio < 0) {
            printf("Anio invalido o vacio. Debe ser un numero positivo. Intente de nuevo.\n");
        }
    } while (strlen(anioStr) == 0 || !validarNumero(anioStr, &v.anio) || v.anio < 0);

    vehiculos[*numVehiculos] = v;
    (*numVehiculos)++;
    printf("Vehiculo registrado.\n");
}
void mostrarInventario(Vehiculo vehiculos[], int numVehiculos) {
    printf("Inventario de Vehiculos Disponibles:\n");
    printf("%5s %15s %15s %15s %10s %10s %5s\n", "ID", "Tipo", "Marca", "Modelo", "Estado", "Precio", "Anio");
    printf("---------------------------------------------------------------\n");
    int count = 0;
    for (int i = 0; i < numVehiculos; i++) {
        if (!vehiculos[i].vendido) {
            printf("%5d %15s %15s %15s %10s %10.2f %5d\n",
                   vehiculos[i].id, vehiculos[i].tipo, vehiculos[i].marca, vehiculos[i].modelo,
                   vehiculos[i].estado, vehiculos[i].precio, vehiculos[i].anio);
            count++;
        }
    }
    if (count == 0) {
        printf("No hay vehiculos disponibles.\n");
    }
}
void registrarCliente(Cliente clientes[], int *numClientes) {
    if (*numClientes >= MAX_CLIENTES) {
        printf("Lista de clientes llena.\n");
        return;
    }

    Cliente c;
    c.id = *numClientes + 1;

    do {
        printf("Nombre: ");
        fgets(c.nombre, sizeof(c.nombre), stdin);
        c.nombre[strcspn(c.nombre, "\n")] = 0;
        if (strlen(c.nombre) == 0 || !validarTexto(c.nombre)) {
            printf("Nombre invalido o vacio. Intente de nuevo.\n");
        }
    } while (strlen(c.nombre) == 0 || !validarTexto(c.nombre));

    char edadStr[10];
    do {
        printf("Edad: ");
        fgets(edadStr, sizeof(edadStr), stdin);
        edadStr[strcspn(edadStr, "\n")] = 0;
        if (strlen(edadStr) == 0 || !validarNumero(edadStr, &c.edad) || c.edad < 0) {
            printf("Edad invalida o vacia. Debe ser un numero positivo. Intente de nuevo.\n");
        }
    } while (strlen(edadStr) == 0 || !validarNumero(edadStr, &c.edad) || c.edad < 0);

    clientes[*numClientes] = c;
    (*numClientes)++;
    printf("Cliente registrado.\n");
}
void buscarVehiculos(Vehiculo vehiculos[], int numVehiculos) {
    if (numVehiculos == 0) {
        printf("No hay vehiculos en el inventario.\n");
        return;
    }

    printf("Criterios de busqueda:\n");
    printf("1. Tipo de vehiculo\n");
    printf("2. Marca\n");
    printf("3. Estado (nuevo/usado)\n");
    printf("4. Presupuesto maximo\n");

    int criterio;
    do {
        printf("Elige un criterio (1-4): ");
        char critStr[10];
        fgets(critStr, sizeof(critStr), stdin);
        critStr[strcspn(critStr, "\n")] = 0;
        if (strlen(critStr) == 0 || !validarNumero(critStr, &criterio) || criterio < 1 || criterio > 4) {
            printf("Criterio invalido. Intente de nuevo.\n");
        }
    } while (criterio < 1 || criterio > 4);

    char filtro[50] = "";
    float presupuesto = -1;

    switch (criterio) {
        case 1:
            do {
                printf("Tipo de vehiculo: ");
                fgets(filtro, sizeof(filtro), stdin);
                filtro[strcspn(filtro, "\n")] = 0;
                if (strlen(filtro) == 0) {
                    printf("Tipo obligatorio. Intente de nuevo.\n");
                }
            } while (strlen(filtro) == 0);
            break;
        case 2:
            do {
                printf("Marca: ");
                fgets(filtro, sizeof(filtro), stdin);
                filtro[strcspn(filtro, "\n")] = 0;
                if (strlen(filtro) == 0) {
                    printf("Marca obligatoria. Intente de nuevo.\n");
                }
            } while (strlen(filtro) == 0);
            break;
        case 3:
            do {
                printf("Estado (nuevo/usado): ");
                fgets(filtro, sizeof(filtro), stdin);
                filtro[strcspn(filtro, "\n")] = 0;
                if (strlen(filtro) == 0 || (strcmp(filtro, "nuevo") != 0 && strcmp(filtro, "usado") != 0)) {
                    printf("Estado invalido. Debe ser 'nuevo' o 'usado'. Intente de nuevo.\n");
                }
            } while (strlen(filtro) == 0 || (strcmp(filtro, "nuevo") != 0 && strcmp(filtro, "usado") != 0));
            break;
        case 4:
            char presStr[20];
            do {
                printf("Presupuesto maximo: ");
                fgets(presStr, sizeof(presStr), stdin);
                presStr[strcspn(presStr, "\n")] = 0;
                if (strlen(presStr) == 0 || !validarFlotante(presStr, &presupuesto) || presupuesto < 0) {
                    printf("Presupuesto invalido. Debe ser un numero positivo. Intente de nuevo.\n");
                }
            } while (strlen(presStr) == 0 || !validarFlotante(presStr, &presupuesto) || presupuesto < 0);
            break;
    }

    printf("Resultados:\n");
    printf("%5s %15s %15s %15s %10s %10s %5s\n", "ID", "Tipo", "Marca", "Modelo", "Estado", "Precio", "Anio");
    printf("---------------------------------------------------------------\n");
    int encontrados = 0;
    for (int i = 0; i < numVehiculos; i++) {
        if (vehiculos[i].vendido) continue; // Solo disponibles
        int match = 0;
        switch (criterio) {
            case 1:
                if (strcmp(vehiculos[i].tipo, filtro) == 0) match = 1;
                break;
            case 2:
                if (strcmp(vehiculos[i].marca, filtro) == 0) match = 1;
                break;
            case 3:
                if (strcmp(vehiculos[i].estado, filtro) == 0) match = 1;
                break;
            case 4:
                if (vehiculos[i].precio <= presupuesto) match = 1;
                break;
        }
        if (match) {
            printf("%5d %15s %15s %15s %10s %10.2f %5d\n",
                   vehiculos[i].id, vehiculos[i].tipo, vehiculos[i].marca, vehiculos[i].modelo,
                   vehiculos[i].estado, vehiculos[i].precio, vehiculos[i].anio);
            encontrados++;
        }
    }
    if (encontrados == 0) {
        printf("No se encontraron vehiculos que coincidan con el criterio.\n");
    }
}
void mostrarVentas(Vehiculo vehiculos[], int numVehiculos, Cliente clientes[], int numClientes, Venta ventas[], int numVentas) {
    if (numVentas == 0) {
        printf("No hay ventas registradas.\n");
        return;
    }

    printf("Ventas Realizadas:\n");
    printf("%5s %15s %15s %15s %10s %10s %5s %20s %15s\n", "ID V", "Tipo", "Marca", "Modelo", "Estado", "Precio", "Anio", "Fecha", "Cliente");
    printf("------------------------------------------------------------------------------------------------------------------\n");

    for (int i = 0; i < numVentas; i++) {
        // Buscar vehiculo
        Vehiculo *veh = NULL;
        for (int j = 0; j < numVehiculos; j++) {
            if (vehiculos[j].id == ventas[i].id_vehiculo) {
                veh = &vehiculos[j];
                break;
            }
        }
        // Buscar cliente
        Cliente *c = NULL;
        for (int j = 0; j < numClientes; j++) {
            if (clientes[j].id == ventas[i].id_cliente) {
                c = &clientes[j];
                break;
            }
        }
        if (veh && c) {
            printf("%5d %15s %15s %15s %10s %10.2f %5d %20s %15s\n",
                   ventas[i].id, veh->tipo, veh->marca, veh->modelo, veh->estado, veh->precio, veh->anio, ventas[i].fecha, c->nombre);
        } else {
            printf("Venta %d: Datos incompletos.\n", ventas[i].id);
        }
    }
}
void realizarVenta(Vehiculo vehiculos[], int *numVehiculos, Cliente clientes[], int numClientes, Venta ventas[], int *numVentas) {
    if (*numVehiculos == 0 || numClientes == 0) {
        printf("No hay vehiculos o clientes.\n");
        return;
    }

    int idVeh, idCli;
    char fecha[20];

    printf("ID del vehiculo a vender: ");
    char idVehStr[10];
    fgets(idVehStr, sizeof(idVehStr), stdin);
    idVehStr[strcspn(idVehStr, "\n")] = 0;
    if (strlen(idVehStr) == 0 || !validarNumero(idVehStr, &idVeh)) {
        printf("ID de vehiculo invalido.\n");
        return;
    }

    int idxVeh = -1;
    for (int i = 0; i < *numVehiculos; i++) {
        if (vehiculos[i].id == idVeh && !vehiculos[i].vendido) {
            idxVeh = i;
            break;
        }
    }
    if (idxVeh == -1) {
        printf("Vehiculo no encontrado o ya vendido.\n");
        return;
    }

    printf("ID del cliente: ");
    char idCliStr[10];
    fgets(idCliStr, sizeof(idCliStr), stdin);
    idCliStr[strcspn(idCliStr, "\n")] = 0;
    if (strlen(idCliStr) == 0 || !validarNumero(idCliStr, &idCli)) {
        printf("ID de cliente invalido.\n");
        return;
    }

    int idxCli = -1;
    for (int i = 0; i < numClientes; i++) {
        if (clientes[i].id == idCli) {
            idxCli = i;
            break;
        }
    }
    if (idxCli == -1) {
        printf("Cliente no encontrado.\n");
        return;
    }

    printf("Fecha de venta (dd/mm/yyyy): ");
    fgets(fecha, sizeof(fecha), stdin);
    fecha[strcspn(fecha, "\n")] = 0;
    if (strlen(fecha) == 0) {
        printf("Fecha obligatoria.\n");
        return;
    }
    // Registrar venta
    Venta venta;
    venta.id = *numVentas + 1;
    venta.id_vehiculo = idVeh;
    venta.id_cliente = idCli;
    strcpy(venta.fecha, fecha);
    ventas[*numVentas] = venta;
    (*numVentas)++;
    // Marcar vehiculo como vendido
    vehiculos[idxVeh].vendido = 1;

    printf("Venta realizada.\n");
}