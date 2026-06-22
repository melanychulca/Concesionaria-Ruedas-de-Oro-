#ifndef funciones_h
#define funciones_h

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct{
    int id;
    char marca[30];
    char modelo[30];
    char tipo[30];
    int anio;
    float precio;
    int usado;
    int disponible;
}Vehiculo;

typedef struct{
    int id;
    char nombre[50];
    int edad;
}Cliente;

typedef struct{
    int idVenta;
    int idCliente;
    int idVehiculo;
    float precioVenta;
}Venta;

void registrarVehiculo();
void mostrarVehiculos();
void buscarVehiculos();

void registrarCliente();
void mostrarClientes();

void realizarVenta();
void mostrarVentas();

void reporteInventario();

#endif
