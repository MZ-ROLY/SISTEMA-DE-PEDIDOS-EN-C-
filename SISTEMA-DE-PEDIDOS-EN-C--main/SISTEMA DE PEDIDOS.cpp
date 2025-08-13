#include <iostream>
#include <string>
#include <cstdlib>
using namespace std;

struct Pedido{
    int id;
    string cliente;
    string producto;
    int cantidad;
    Pedido* siguiente;
};

Pedido* listaPedidos = NULL;

bool existeID(Pedido* lista, int id);
void insertarPedido(Pedido*& lista, int id, string cliente, string producto, int cantidad);
void mostrarPedidos(Pedido* lista);
void buscarPedido(Pedido* lista, int id);
void eliminarPedido(Pedido*& lista, int id);
void modificarPedido(Pedido* lista, int id);
int contarPedidos(Pedido* lista);
void menu();

int main(){
    menu();
    return 0;
}

bool existeID(Pedido* lista,int id){
    Pedido* temp=lista;
    while(temp!=NULL){
        if(temp->id==id){
            return true;
        }
        temp=temp->siguiente;
    }
    return false;
}

void insertarPedido(Pedido*& lista,int id,string cliente,string producto,int cantidad){
    Pedido* nuevoPedido=new Pedido();
    nuevoPedido->id=id;
    nuevoPedido->cliente=cliente;
    nuevoPedido->producto=producto;
    nuevoPedido->cantidad=cantidad;
    nuevoPedido->siguiente=NULL;
    if(lista==NULL){
        lista=nuevoPedido;
    }else{
        Pedido* temp=lista;
        while(temp->siguiente!=NULL){
            temp=temp->siguiente;
        }
        temp->siguiente=nuevoPedido;
    }
    cout<<"Pedido agregado correctamente."<<endl;
}

void mostrarPedidos(Pedido* lista){
    if(lista==NULL){
        cout<<"No hay pedidos para mostrar."<<endl;
        return;
    }
    cout<<"Lista de pedidos:"<<endl;
    Pedido* temp=lista;
    while(temp!=NULL){
        cout<<"ID: "<<temp->id<<", Cliente: "<<temp->cliente<<", Producto: "<<temp->producto<<", Cantidad: "<<temp->cantidad<<endl;
        temp=temp->siguiente;
    }
}

void buscarPedido(Pedido* lista,int id){
    Pedido* temp=lista;
    while(temp!=NULL&&temp->id!=id){
        temp=temp->siguiente;
    }
    if(temp==NULL){
        cout<<"Pedido con ID "<<id<<" no encontrado."<<endl;
    }else{
        cout<<"Pedido encontrado: ID: "<<temp->id<<", Cliente: "<<temp->cliente<<", Producto: "<<temp->producto<<", Cantidad: "<<temp->cantidad<<endl;
    }
}

void eliminarPedido(Pedido*& lista,int id){
    Pedido* temp=lista;
    Pedido* anterior=NULL;
    while(temp!=NULL&&temp->id!=id){
        anterior=temp;
        temp=temp->siguiente;
    }
    if(temp==NULL){
        cout<<"Pedido con ID "<<id<<" no encontrado."<<endl;
        return;
    }
    if(anterior==NULL){
        lista=lista->siguiente;
    }else{
        anterior->siguiente=temp->siguiente;
    }
    delete temp;
    cout<<"Pedido eliminado correctamente."<<endl;
}

void modificarPedido(Pedido* lista,int id){
    Pedido* temp=lista;
    while(temp!=NULL&&temp->id!=id){
        temp=temp->siguiente;
    }
    if(temp==NULL){
        cout<<"Pedido con ID "<<id<<" no encontrado."<<endl;
    }else{
        cout<<"Modificando el pedido ID "<<id<<endl;
        cout<<"Nombre actual cliente: "<<temp->cliente<<endl;
        cout<<"Ingrese el nuevo nombre del cliente:";
        cin.ignore();
        string nuevoCliente;
        getline(cin,nuevoCliente);
        if(!nuevoCliente.empty()){
            temp->cliente=nuevoCliente;
        }
        cout<<"Producto actual: "<<temp->producto<<endl;
        cout<<"Ingrese el nuevo producto que desea adquirir:";
        string nuevoProducto;
        getline(cin,nuevoProducto);
        if(!nuevoProducto.empty()){
            temp->producto=nuevoProducto;
        }
        cout<<"Cantidad actual: "<<temp->cantidad<<endl;
        cout<<"Ingrese la nueva cantidad que quiere ordenar:";
        int nuevaCantidad;
        cin>>nuevaCantidad;
        if(nuevaCantidad>0){
            temp->cantidad=nuevaCantidad;
        }
        cout<<"Pedido modificado correctamente."<<endl;
    }
}

int contarPedidos(Pedido* lista){
    int contador=0;
    Pedido* temp=lista;
    while(temp!=NULL){
        contador++;
        temp=temp->siguiente;
    }
    return contador;
}

void menu(){
    int opcion;
    int id;
    string cliente;
    string producto;
    int cantidad;
    do{
        cout<<"\n--- Sistema de Pedidos ---"<<endl;
        cout<<"1. Agregar pedidos"<<endl;
        cout<<"2. Mostrar los pedidos"<<endl;
        cout<<"3. Buscar el pedido por ID"<<endl;
        cout<<"4. Eliminar el pedido por ID"<<endl;
        cout<<"5. Modificar el pedido por ID"<<endl;
        cout<<"6. Contar los pedidos"<<endl;
        cout<<"7. Salir"<<endl;
        cout<<"Ingrese una opcion:";
        cin>>opcion;
        switch(opcion){
            case 1:
                cout<<"Ingrese el ID del pedido:";
                cin>>id;
                if(existeID(listaPedidos,id)){
                    cout<<"Error: El ID "<<id<<" ya esta en uso. Intenta con un nuevo ID."<<endl;
                    break;
                }
                cin.ignore();
                cout<<"Ingrese el nombre del cliente:";
                getline(cin,cliente);
                cout<<"Ingrese el nombre del producto que desea adquirir:";
                getline(cin,producto);
                cout<<"Ingrese la cantidad del producto que desea ordenar:";
                cin>>cantidad;
                insertarPedido(listaPedidos,id,cliente,producto,cantidad);
                break;
            case 2:
                mostrarPedidos(listaPedidos);
                break;
            case 3:
                cout<<"Ingrese el ID del pedido a buscar:";
                cin>>id;
                buscarPedido(listaPedidos,id);
                break;
            case 4:
                cout<<"Ingrese el ID del pedido a eliminar:";
                cin>>id;
                eliminarPedido(listaPedidos,id);
                break;
            case 5:
                cout<<"Ingrese el ID del pedido a modificar:";
                cin>>id;
                modificarPedido(listaPedidos,id);
                break;
            case 6:
                cout<<"Total de pedidos ordenados: "<<contarPedidos(listaPedidos)<<endl;
                break;
            case 7:
                cout<<"Saliendo del sistema..."<<endl;
                break;
            default:
                cout<<"Error."<<endl;
        }
    }while(opcion!=7);
}