#ifndef FUNCIONES_H
#define FUNCIONES_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_VEHICULOS 100
#define MAX_CLIENTES 100
#define MAX_VENTAS 100

typedef struct {
    int id;
    char tipo[50];
    char marca[50];
    char modelo[50];
    char estado[10]; // "nuevo" o "usado"
    float precio;
    int anio;
    int vendido; // 0: disponible, 1: vendido
} Vehiculo;

typedef struct {
    int id;
    char nombre[100];
    int edad;
} Cliente;

typedef struct {
    int id;
    int id_vehiculo;
    int id_cliente;
    char fecha[20]; // formato dd/mm/yyyy
} Venta;

// Prototipos de funciones
void cargarDatos(Vehiculo vehiculos[], int *numVehiculos, Cliente clientes[], int *numClientes, Venta ventas[], int *numVentas);
void guardarDatos(Vehiculo vehiculos[], int numVehiculos, Cliente clientes[], int numClientes, Venta ventas[], int numVentas);
void registrarVehiculo(Vehiculo vehiculos[], int *numVehiculos);
void mostrarInventario(Vehiculo vehiculos[], int numVehiculos);
void registrarCliente(Cliente clientes[], int *numClientes);
void buscarVehiculos(Vehiculo vehiculos[], int numVehiculos);
void realizarVenta(Vehiculo vehiculos[], int *numVehiculos, Cliente clientes[], int numClientes, Venta ventas[], int *numVentas);
int validarTexto(const char *str);
int validarNumero(const char *str, int *valor);
int validarFlotante(const char *str, float *valor);
void mostrarVentas(Vehiculo vehiculos[], int numVehiculos, Cliente clientes[], int numClientes, Venta ventas[], int numVentas);

#endif