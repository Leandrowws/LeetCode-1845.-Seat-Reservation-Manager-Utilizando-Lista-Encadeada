#include <stdio.h>
#include <stdlib.h>

typedef struct seatmanager {
    struct seatmanager *prox;
    int num;
    char ocupado; // 's' = sim, 'n' = nao
} SeatManager;

typedef struct {
    SeatManager *inicio;
} Lista;

void CriarLista(Lista *lista) {
    lista->inicio = NULL;
}

void Inserir(Lista *lista, int num) {

    SeatManager *aux;
    SeatManager *novo = (SeatManager*)malloc(sizeof(SeatManager));

    novo->num = num;
    novo->ocupado = 'n';
    novo->prox = NULL;

    if(lista->inicio == NULL) {
        lista->inicio = novo;
    } else {

        aux = lista->inicio;

        while(aux->prox != NULL) {
            aux = aux->prox;
        }

        aux->prox = novo;
    }
}

SeatManager* seatManagerCreate(int n) {

    Lista lista;
    CriarLista(&lista);

    for(int i = 1; i <= n; i++) {
        Inserir(&lista, i);
    }

    return lista.inicio;
}

int seatManagerReserve(SeatManager* obj) {

    SeatManager *aux = obj;

    while(aux != NULL && aux->ocupado != 'n') {
        aux = aux->prox;
    }

    if(aux != NULL) {
        aux->ocupado = 's';
        return aux->num;
    }

    return 0;
}

void seatManagerUnreserve(SeatManager* obj, int seatNumber) {

    SeatManager *aux = obj;

    while(aux != NULL && aux->num != seatNumber) {
        aux = aux->prox;
    }

    if(aux != NULL) {
        aux->ocupado = 'n';
    }
}

void seatManagerFree(SeatManager* obj) {

    while(obj != NULL) {

        SeatManager *aux = obj;
        obj = obj->prox;

        free(aux);
    }
}

void MostrarAssentos(SeatManager *obj) {

    SeatManager *aux = obj;

    printf("\nEstado dos assentos:\n");

    while(aux != NULL) {

        printf("Assento %d -> %c\n",
               aux->num,
               aux->ocupado);

        aux = aux->prox;
    }

    printf("\n");
}

int main() {

    SeatManager *manager = seatManagerCreate(5);

    MostrarAssentos(manager);

    printf("Reservando: %d\n", seatManagerReserve(manager));
    printf("Reservando: %d\n", seatManagerReserve(manager));
    printf("Reservando: %d\n", seatManagerReserve(manager));

    MostrarAssentos(manager);

    printf("Liberando assento 2\n");
    seatManagerUnreserve(manager, 2);

    MostrarAssentos(manager);

    printf("Reservando novamente: %d\n",
           seatManagerReserve(manager));

    MostrarAssentos(manager);

    seatManagerFree(manager);

    return 0;
}
