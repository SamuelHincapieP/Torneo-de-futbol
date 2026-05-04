#define _CRT_SECURE_NO_WARNINGS
#include <cstdio>
#include <cstring>

struct Equipo {
    char nombre[50];
    int partidosJugados;
    int partidosGanados;
    int partidosEmpatados;
    int partidosPerdidos;
    int puntos;
};

void calcularDatos(Equipo& e) {
    e.partidosEmpatados = e.puntos - (3 * e.partidosGanados);
    e.partidosPerdidos = e.partidosJugados - e.partidosGanados - e.partidosEmpatados;
}

int validarEquipo(Equipo e) {
    if (e.puntos != (3 * e.partidosGanados + e.partidosEmpatados)) return 0;
    if (e.partidosJugados != (e.partidosGanados + e.partidosEmpatados + e.partidosPerdidos)) return 0;
    return 1;
}

void mostrarTabla(Equipo equipos[], int n) {
    printf("\n%-25s %5s %5s %5s %5s %5s\n", "Equipo", "PJ", "PG", "PE", "PP", "Pts");
    for (int i = 0; i < n; i++) {
        printf("%-25s %5d %5d %5d %5d %5d\n",
            equipos[i].nombre,
            equipos[i].partidosJugados,
            equipos[i].partidosGanados,
            equipos[i].partidosEmpatados,
            equipos[i].partidosPerdidos,
            equipos[i].puntos);
    }
}

void ordenarMayor(Equipo equipos[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (equipos[i].puntos < equipos[j].puntos) {
                Equipo aux = equipos[i];
                equipos[i] = equipos[j];
                equipos[j] = aux;
            }
        }
    }
}

void ordenarMenor(Equipo equipos[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (equipos[i].puntos > equipos[j].puntos) {
                Equipo aux = equipos[i];
                equipos[i] = equipos[j];
                equipos[j] = aux;
            }
        }
    }
}

void equipoMasEmpates(Equipo equipos[], int n) {
    int max = -1;
    int pos = -1;

    for (int i = 0; i < n; i++) {
        if (equipos[i].partidosEmpatados > max) {
            max = equipos[i].partidosEmpatados;
            pos = i;
        }
    }

    if (pos != -1) {
        printf("\nEquipo con mas empates: %s (%d empates)\n",
            equipos[pos].nombre,
            equipos[pos].partidosEmpatados);
    }
}

void buscarEquipo(Equipo equipos[], int n) {
    char nombre[50];
    printf("Ingrese nombre: ");
    scanf(" %[^\n]", nombre);

    for (int i = 0; i < n; i++) {
        if (strcmp(nombre, equipos[i].nombre) == 0) {
            printf("\nEncontrado:\n");
            printf("%s PJ:%d PG:%d PE:%d PP:%d Pts:%d\n",
                equipos[i].nombre,
                equipos[i].partidosJugados,
                equipos[i].partidosGanados,
                equipos[i].partidosEmpatados,
                equipos[i].partidosPerdidos,
                equipos[i].puntos);
            return;
        }
    }

    printf("Equipo no encontrado\n");
}

void agregarEquipo(Equipo equipos[], int& n, int& contador) {
    if (contador >= 4) {
        printf("No se pueden agregar mas de 4 equipos\n");
        return;
    }

    Equipo nuevo;

    printf("Nombre: ");
    scanf(" %[^\n]", nuevo.nombre);

    printf("PJ: "); scanf("%d", &nuevo.partidosJugados);
    printf("PG: "); scanf("%d", &nuevo.partidosGanados);
    printf("PE: "); scanf("%d", &nuevo.partidosEmpatados);
    printf("PP: "); scanf("%d", &nuevo.partidosPerdidos);
    printf("Puntos: "); scanf("%d", &nuevo.puntos);

    if (validarEquipo(nuevo)) {
        equipos[n++] = nuevo;
        contador++;
        printf("Equipo agregado correctamente\n");
    }
    else {
        printf("Error: datos inconsistentes\n");
    }
}

int main() {
    Equipo equipos[20] = {
        {"Andromeda FC",12,4,0,0,13},
        {"Vulcano Academia",11,2,0,0,10},
        {"Orion Confederacion",11,4,0,0,14},
        {"Sirio Estrellas",10,6,0,0,20},
        {"Caronte Titanes",11,1,0,0,6},
        {"Quiron Cometas",10,5,0,0,17},
        {"Pegaso Pulsares",11,7,0,0,24},
        {"Osos Cosmicos",11,5,0,0,18},
        {"Via Lactea Nomadas",11,6,0,0,20},
        {"Leonidas FC",11,5,0,0,16},
        {"Cangrejo Fortaleza",11,4,0,0,16},
        {"Cefeo Cumulo",11,3,0,0,14},
        {"Atletico Interestelar",11,4,0,0,16},
        {"Deportivo Galactico",11,2,0,0,8},
        {"Estrella Estelar",11,5,0,0,17},
        {"Inter Galaxia",10,2,0,0,10}
    };

    int n = 16;
    int contador = 0;

    // reconstrucción de datos
    for (int i = 0; i < n; i++) {
        calcularDatos(equipos[i]);
    }

    int opcion;

    do {
        printf("\n1. Mayor a menor\n");
        printf("2. Menor a mayor\n");
        printf("3. Mas empates\n");
        printf("4. Buscar equipo\n");
        printf("5. Agregar equipo\n");
        printf("0. Salir\n");
        printf("Opcion: ");
        scanf("%d", &opcion);

        switch (opcion) {
        case 1:
            ordenarMayor(equipos, n);
            mostrarTabla(equipos, n);
            break;
        case 2:
            ordenarMenor(equipos, n);
            mostrarTabla(equipos, n);
            break;
        case 3:
            equipoMasEmpates(equipos, n);
            break;
        case 4:
            buscarEquipo(equipos, n);
            break;
        case 5:
            agregarEquipo(equipos, n, contador);
            break;
        }

    } while (opcion != 0);

    return 0;
}