#include "funciones.h"

void registrarVehiculo(){

    Vehiculo v;

    FILE *archivo = fopen("vehiculos.dat","ab");

    if(archivo == NULL){
        printf("Error al abrir archivo.\n");
        return;
    }

    printf("\nID: ");
    scanf("%d",&v.id);

    printf("Marca: ");
    scanf(" %29[^\n]",v.marca);

    printf("Modelo: ");
    scanf(" %29[^\n]",v.modelo);

    printf("Tipo: ");
    scanf(" %29[^\n]",v.tipo);

    printf("Anio: ");
    scanf("%d",&v.anio);

    printf("Precio: ");
    scanf("%f",&v.precio);

    printf("Es usado? (1=Si 0=No): ");
    scanf("%d",&v.usado);

    v.disponible = 1;

    fwrite(&v,sizeof(Vehiculo),1,archivo);

    fclose(archivo);

    printf("\nVehiculo registrado correctamente.\n");
}

void mostrarVehiculos(){

    Vehiculo v;

    FILE *archivo = fopen("vehiculos.dat","rb");

    if(archivo == NULL){
        printf("\nNo existen vehiculos.\n");
        return;
    }

    printf("\n===== INVENTARIO =====\n");

    while(fread(&v,sizeof(Vehiculo),1,archivo)){

        printf("\nID: %d",v.id);
        printf("\nMarca: %s",v.marca);
        printf("\nModelo: %s",v.modelo);
        printf("\nTipo: %s",v.tipo);
        printf("\nAnio: %d",v.anio);
        printf("\nPrecio: %.2f",v.precio);
        printf("\nEstado: %s",
               v.disponible ? "Disponible" : "Vendido");
        printf("\n------------------------");
    }

    fclose(archivo);
}

void buscarVehiculos(){

    Vehiculo v;

    char marca[30];
    char tipo[30];
    float presupuesto;
    int usado;

    FILE *archivo = fopen("vehiculos.dat","rb");

    if(archivo == NULL){
        printf("\nNo existen vehiculos.\n");
        return;
    }

    printf("\nMarca: ");
    scanf(" %29[^\n]",marca);

    printf("Tipo: ");
    scanf(" %29[^\n]",tipo);

    printf("Usado? (1=Si 0=No): ");
    scanf("%d",&usado);

    printf("Presupuesto maximo: ");
    scanf("%f",&presupuesto);

    int encontrados = 0;

    printf("\n===== RESULTADOS =====\n");

    while(fread(&v,sizeof(Vehiculo),1,archivo)){

        if(strcmp(v.marca,marca)==0 &&
           strcmp(v.tipo,tipo)==0 &&
           v.usado==usado &&
           v.precio<=presupuesto &&
           v.disponible==1){

            encontrados++;

            printf("\nID: %d",v.id);
            printf("\nMarca: %s",v.marca);
            printf("\nModelo: %s",v.modelo);
            printf("\nPrecio: %.2f",v.precio);
            printf("\n----------------------");
        }
    }

    if(encontrados==0)
        printf("\nNo se encontraron coincidencias.\n");

    fclose(archivo);
}

void registrarCliente(){

    Cliente c;

    FILE *archivo = fopen("clientes.dat","ab");

    if(archivo == NULL){
        printf("\nError archivo clientes.\n");
        return;
    }

    printf("\nID Cliente: ");
    scanf("%d",&c.id);

    printf("Nombre: ");
    scanf(" %49[^\n]",c.nombre);

    printf("Edad: ");
    scanf("%d",&c.edad);

    fwrite(&c,sizeof(Cliente),1,archivo);

    fclose(archivo);

    printf("\nCliente registrado.\n");
}

void mostrarClientes(){

    Cliente c;

    FILE *archivo = fopen("clientes.dat","rb");

    if(archivo == NULL){
        printf("\nNo existen clientes.\n");
        return;
    }

    while(fread(&c,sizeof(Cliente),1,archivo)){

        printf("\nID: %d",c.id);
        printf("\nNombre: %s",c.nombre);
        printf("\nEdad: %d",c.edad);
        printf("\n--------------------");
    }

    fclose(archivo);
}

void realizarVenta(){

    int idCliente;
    int idVehiculo;

    printf("\nID Cliente: ");
    scanf("%d",&idCliente);

    printf("ID Vehiculo: ");
    scanf("%d",&idVehiculo);

    FILE *vehiculos = fopen("vehiculos.dat","rb+");

    if(vehiculos == NULL){
        printf("\nArchivo vehiculos no encontrado.\n");
        return;
    }

    Vehiculo v;
    int encontrado = 0;

    while(fread(&v,sizeof(Vehiculo),1,vehiculos)){

        if(v.id == idVehiculo && v.disponible == 1){

            encontrado = 1;

            Venta venta;

            FILE *ventas = fopen("ventas.dat","ab");

            if(ventas == NULL){
                fclose(vehiculos);
                return;
            }

            venta.idVenta = rand()%10000;
            venta.idCliente = idCliente;
            venta.idVehiculo = idVehiculo;
            venta.precioVenta = v.precio;

            fwrite(&venta,sizeof(Venta),1,ventas);

            fclose(ventas);

            v.disponible = 0;

            fseek(vehiculos,
                  -sizeof(Vehiculo),
                  SEEK_CUR);

            fwrite(&v,sizeof(Vehiculo),1,vehiculos);

            printf("\nVenta realizada correctamente.\n");

            break;
        }
    }

    if(!encontrado){
        printf("\nVehiculo no disponible.\n");
    }

    fclose(vehiculos);
}

void mostrarVentas(){

    Venta v;

    FILE *archivo = fopen("ventas.dat","rb");

    if(archivo == NULL){
        printf("\nNo existen ventas.\n");
        return;
    }

    while(fread(&v,sizeof(Venta),1,archivo)){

        printf("\nID Venta: %d",v.idVenta);
        printf("\nID Cliente: %d",v.idCliente);
        printf("\nID Vehiculo: %d",v.idVehiculo);
        printf("\nPrecio Venta: %.2f",v.precioVenta);
        printf("\n--------------------------");
    }

    fclose(archivo);
}

void reporteInventario(){

    Vehiculo v;

    FILE *archivo = fopen("vehiculos.dat","rb");

    if(archivo == NULL){
        printf("\nNo existen datos.\n");
        return;
    }

    int disponibles = 0;
    int vendidos = 0;
    float total = 0;

    while(fread(&v,sizeof(Vehiculo),1,archivo)){

        total += v.precio;

        if(v.disponible)
            disponibles++;
        else
            vendidos++;
    }

    fclose(archivo);

    printf("\n===== REPORTE =====");
    printf("\nVehiculos disponibles: %d",disponibles);
    printf("\nVehiculos vendidos: %d",vendidos);
    printf("\nValor inventario: %.2f",total);
    printf("\n");
}
