#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define LINHAS 5
#define COLUNAS 5

// --- Mapa
char mapa[LINHAS][COLUNAS] = {
    {' ', ' ', ' ', ' ', 'C'},
    {' ', ' ', ' ', 'T', ' '},
    {' ', ' ', 'F', ' ', ' '},
    {' ', ' ', ' ', ' ', ' '},
    {'°', ' ', ' ', ' ', ' '}
};

int posX = 4; // Linha inicial da heroína
int posY = 0; // Coluna inicial da heroína

// --- Structs

typedef struct {
    char nome[20];
    int quantidade;
} Item;

typedef struct {
    char nome[50];
    int logica;
    int astucia;
    int percepcao;
    int vida;
    int vidaMaxima;
    int nivel;
    int experiencia;
    Item inventario[10];
    int numItens;
} Heroina;

typedef struct {
    char nome[30];
    int vida;
    int ataque;
} Monstro;

// --- Protótipos das funções

void cadastrarNomeHeroina(Heroina *h);
void introducao();
void explicarContexto();
void cenaFornalha(Heroina *h);
void cenaTorreSombria(Heroina *h);
void cenaFinal(Heroina *h);
void combate(Heroina *h, Monstro m);
Monstro criarMonstro(const char* nome, int vida, int ataque);
void mostrarStatus(Heroina h);
void mostrarVida(int vida, int maxVida);
void adicionarItem(Heroina *h, const char *nomeItem);
void verificarLevelUp(Heroina *h);

void mostrarMapa();
void moverHeroina();
void explorarMapa(Heroina *h);


void mostrarMapa() {
    printf("\nMapa de Elaria:\n");
    for (int i = 0; i < LINHAS; i++) {
        for (int j = 0; j < COLUNAS; j++) {
            if (i == posX && j == posY) {
                printf("[H]");  // Mostra a heroína na posição atual
            } else {
                printf("[%c]", mapa[i][j]);
            }
        }
        printf("\n");
    }
    printf("Use 8 (cima), 4 (esquerda), 2 (baixo), 6 (direita) para mover.\n");
}

void moverHeroina() {
    char comando;
    printf("Escolha sua direção (8/4/2/6): ");
    scanf(" %c", &comando);

    int novaX = posX;
    int novaY = posY;

    switch (comando) {
        case '8': novaX--; break;
        case '2': novaX++; break;
        case '4': novaY--; break;
        case '6': novaY++; break;
        default: printf("Comando inválido.\n"); return;
    }

    if (novaX >= 0 && novaX < LINHAS && novaY >= 0 && novaY < COLUNAS) {
        posX = novaX;
        posY = novaY;
    } else {
        printf("Você não pode sair do mapa!\n");
    }
}

void explorarMapa(Heroina *h) {
    int jogoAtivo = 1;
    while (jogoAtivo) {
        mostrarMapa();
        moverHeroina();

        char posicaoAtual = mapa[posX][posY];

        if (posicaoAtual == 'F') {
            cenaFornalha(h);
            combate(h, criarMonstro("Vulkar, Sentinela da Fornalha", 15, 4));
            mapa[posX][posY] = ' '; // Marca o local como vazio para não repetir
        } 
        else if (posicaoAtual == 'T') {
            cenaTorreSombria(h);
            combate(h, criarMonstro("Sombra Espelhada: Veyron", 18, 5));
            mapa[posX][posY] = ' ';
        } 
        else if (posicaoAtual == 'C') {
            combate(h, criarMonstro("O grande UMBRAAK", 25, 6));
            cenaFinal(h);
            jogoAtivo = 0;
        }
    }
}

void cadastrarNomeHeroina(Heroina *h) {
    printf("Antes de tudo, diga-me... qual nome você adota, para ser uma heroína hoje?:\n> ");
    fgets(h->nome, sizeof(h->nome), stdin);

    size_t len = strlen(h->nome);
    if (len > 0 && h->nome[len - 1] == '\n') {
        h->nome[len - 1] = '\0';
    }

    if (strlen(h->nome) == 0) {
        printf("Nome inválido. Tente novamente.\n");
        cadastrarNomeHeroina(h);
    } else {
        printf("\nMuito bem, %s... que sua jornada seja lendária.\n\n", h->nome);
    }
}

void introducao() {
    // Seu código original da introdução
    printf("\n                   +------------------------------------+\n");
    printf("                   ¦                                    ¦\n");
    printf("                   ¦      Bem-vinda à Elaria, Heroína!  ¦\n");
    printf("                   ¦   O Espelho Celeste precisa ser    ¦\n");
    printf("                   ¦         reconstruído novamente.    ¦\n");
    printf("                   ¦                                    ¦\n");
    printf("                   +------------------------------------+\n\n");
}

void explicarContexto() {
    // Seu código original do contexto
    printf("+----------------------------------------------------------------------+\n");
    printf("¦                     O UNIVERSO DE ELARIA ESTÁ EM RISCO              ¦\n");
    printf("+----------------------------------------------------------------------+\n\n");
    printf("Há eras, as constelações guiavam o destino, mantinham o equilíbrio e protegiam os mundos.\n");
    printf("No centro de tudo existia o Espelho Celeste, um artefato ancestral forjado pelas mãos\n");
    printf("de estrelas conscientes.\n\n");
    printf("Porém, uma entidade esquecida — Umbraak — rompeu o ciclo cósmico, espalhando fragmentos\n");
    printf("do Espelho pelos domínios do tempo e espaço. Sem ele, as constelações se apagaram,\n");
    printf("as memórias do mundo começaram a se distorcer... e Elaria mergulhou em caos e escuridão.\n\n");
    printf("Você, heroína desperta, é a última esperança.\n\n");
    printf("********************************************************************************************************\n");
    printf("\nSua missão é reunir os Fragmentos de Fogo, Sombra e Estelar para alcançar a Câmara Astral, no Centro do Universo\n");
    printf("reconstruir o Espelho Celeste, e decidir o destino final de Elaria — e o seu próprio.\n\n");
    printf("Boa sorte, viajante das estrelas... Você começa com 20 vidas e suas habilidades são : Lógica, Astúcia e Precepção!\n\n");
    printf("\n\nAbaixo está o mapa de Elaria, cada um dos pontos está com um Fragmento do Espelho que você precisa recuperar: vá nessa ordem\n1.Fornalha Ardente (F), \n2.Torre das Sombras (T), \n3. Centro do Universo(C), que está na Câmara Astral com o último pedaço do espelho \n");
}

void mostrarVida(int vida, int maxVida) {
    printf("| HP: [");
    int barra = (vida * 20) / maxVida;//20 é o inicial de vida, antes de pegar item, e 40 é o maximo de vida, somando com as vidas que ganha quando recebe os itens e nivel
    for (int i = 0; i < 20; i++) {
        if (i < barra) printf("#");
        else printf(" ");
    }
    printf("] %d/%d\n", vida, maxVida);
}

void mostrarStatus(Heroina h) {
	if(h.nivel ==1){
    printf("\n-----------------------------------------------\n");
    printf("| Heroína: %-20s                           \n", h.nome);
    printf("| Nível: %-3d  XP: %-3d                    \n", h.nivel, h.experiencia);
    printf("| Lógica: %-5d Astúcia: %-5d Percepção: %-5d    \n", h.logica, h.astucia, h.percepcao);
    mostrarVida(h.vida, h.vidaMaxima); 
    printf("-----------------------------------------------\n");
	}
	else {
    printf("\n-----------------------------------------------\n");
    printf("| Heroína: %-20s                           \n", h.nome);
    printf("| Nível: %-3d +10 vidas   XP: %-3d                    \n", h.nivel, h.experiencia);
    printf("| Lógica: %-5d Astúcia: %-5d Percepção: %-5d    \n", h.logica, h.astucia, h.percepcao);
    mostrarVida(h.vida, h.vidaMaxima); 
    printf("-----------------------------------------------\n");
	}
}

void adicionarItem(Heroina *h, const char *nomeItem) {//fragmentos do espelho
    for (int i = 0; i < h->numItens; i++) {
        if (strcmp(h->inventario[i].nome, nomeItem) == 0) {
            h->inventario[i].quantidade++;
            return;
        }
    }
    strcpy(h->inventario[h->numItens].nome, nomeItem);
    h->inventario[h->numItens].quantidade = 1;
    h->numItens++;
    h->vida += 5; // Ganha 5 vidas ao pegar item (fragmentos do espelho) 
    h->vidaMaxima += 5;
    printf("Você recebeu o item: %s (+5 de vida)\n\n\n\n", nomeItem);
}

void verificarLevelUp(Heroina *h) {//Cada monstro dá 10 de XP (então após derrotar 2, você sobe de nível), antes de enfrentar UMBRAAK
    int xpNecessaria = h->nivel * 15;
    if (h->experiencia >= xpNecessaria) {
        h->nivel++;
        h->experiencia = 0;
        h->vida += 10;
        h->vidaMaxima += 10;
        h->logica++;
        h->astucia++;
        h->percepcao++;
        printf("\nVocê subiu para o nível %d! Seus atributos aumentaram!\n", h->nivel);
    }
}

Monstro criarMonstro(const char* nome, int vida, int ataque) {
    Monstro m;
    strcpy(m.nome, nome);
    m.vida = vida;
    m.ataque = ataque;
    return m;
}

void asciiMonstro(const char* nome) {//monstro 1° fase
    if (strcmp(nome, "Vulkar, Sentinela da Fornalha") == 0) {
    printf("  ~Vulkar, o guardião do fogo, aparece e você precisa passar por ele (derrotá-lo), para sair da Fornalha com o Fragmento!~\n");
    printf("___________________________________________\n");
    printf("___                                     ___\n");
    printf("___          (  )   (  )      ||        ___\n");
    printf("___          |( o) ( o )|    ||         ___\n");
    printf("___         |     ^     |   ||          ___\n");
    printf("___        |   |_____|   | ||           ___\n");
    printf("___        |    |___|    |||            ___\n");
    printf("___        |___|    |___||              ___\n");
    printf("___       |     ___     |               ___\n");
    printf("___      |     |   |     |              ___\n");
    printf("___   |  |     (   )     |  |     |    |___\n");
    printf("___ |  | |     |   |     | | |  |    |  ___\n");    
    printf("___ |_|| |_____| | |_____|||__|||__| || ___\n");
    printf("___________________________________________\n");
} 
    else if (strcmp(nome, "Sombra Espelhada: Veyron") == 0) {//monstro 2° fase
    printf(" ~Veyron, o reflexo sombrio, aparece e você precisa passar por ele (derrotá-lo), para sair da Torre com o Fragmento!~\n");
    printf("_________________________________________\n");
    printf("___     .-||||||-.  .-|||||||-.       ___\n");
    printf("___    |        | |        |     |    ___\n");
    printf("___   |  ()  ()  | |  ()  ()  |   |   ___\n");
    printf("___    |   ..   | |   ..    |      |  ___\n");
    printf("___   , '-.__.-' |  '-.__.-'|      || ___\n");
    printf("___'''|        |    |        |'''     ___\n");
    printf("______________||______||_________________\n");
} 
    else if (strcmp(nome, "O grande UMBRAAK") == 0) { //monstro do nivel 2 e antes da 3° fase, boss fight
	printf("_________________________________________\n");
	printf("___     UMBRAAK, DEVORADOR DE LUZ     ___\n");
	printf("___         E DILACERADOR DO TEMPO    ___\n");
	printf("___                                   ___\n");
	printf("___            ¦¦¦¦¦¦¦¦¦¦¦            ___\n");
	printf("___         ¦¦¦¦¦¦¦¦¦¦¦¦¦¦¦¦¦         ___\n");
	printf("___       ¦¦¦¦¦¦¦¦¦¦¦¦¦¦¦¦¦¦¦¦¦       ___\n");
	printf("___      ¦¦¦¦¦¦¦¦¦¦     ¦¦¦¦¦¦¦¦      ___\n");
	printf("___     ¦¦¦¦¦¦¦¦¦  ¦¦¦¦¦  ¦¦¦¦¦¦¦     ___\n");
	printf("___     ¦¦¦¦¦¦¦¦  ¦¦ ¦¦¦¦ ¦¦¦¦¦¦      ___\n");
	printf("___     ¦¦¦¦¦¦¦¦  ¦¦¦¦¦ ¦¦ ¦¦¦¦¦¦     ___\n");
	printf("___     ¦¦¦¦¦¦¦¦¦ ¦¦ ¦¦¦¦ ¦¦¦¦¦¦¦     ___\n");
	printf("___     ¦¦¦¦¦¦¦¦¦  ¦¦¦¦  ¦¦¦¦¦¦¦      ___\n");
	printf("___      ¦¦¦¦¦¦¦¦¦¦    ¦¦¦¦¦¦¦        ___\n");
	printf("___       ¦¦¦¦¦¦¦¦¦¦¦¦¦¦¦¦¦¦¦         ___\n");
	printf("___        ¦¦¦¦¦¦¦¦¦¦¦¦¦¦¦¦           ___\n");
	printf("___          ¦¦¦¦¦¦¦¦¦¦¦              ___\n");
	printf("___                                   ___\n");
	printf("___    'EU SOU O FIM DO CICLO.        ___\n");
	printf("___     O OLHAR QUE APAGA ESTRELAS.'  ___\n");
	printf("_________________________________________\n");
    printf(" Você está perto do centro do Universo, mas devorador do tempo e luz aparece e você precisa passar por ele (derrotá-lo), para pegar o último\n");
    printf("fragmento do Espelho que está no núcleo do Universo, na Câmara Astral,  e assim, reconstruí-lo! \n");
    }
}

void combate(Heroina *h, Monstro m) {
    asciiMonstro(m.nome);
    printf("\nUm confronto se aproxima... %s emerge das sombras!\n", m.nome);

    while (h->vida > 0 && m.vida > 0) {
        mostrarStatus(*h);
        printf("Inimigo: %s | Vida: %d\n", m.nome, m.vida);

        printf("\nEscolha sua ação:\n");
        printf("1. Ataque Direto\n2. Ataque Astuto\n3. Observação\n> ");
        int escolha, dano = 0;
        scanf("%d", &escolha);

        switch (escolha) {
            case 1:
                dano = h->logica + rand() % 4;
                printf("\nVocê canaliza sua lógica e desfere um golpe preciso!\n");
                break;
            case 2:
                dano = h->astucia + rand() % 2;
                printf("\nCom um movimento inesperado, você confunde o inimigo e ataca com astúcia!\n");
                break;
            case 3:
                h->percepcao++;
                printf("\nVocê observa em silêncio... e descobre uma falha na defesa de %s.\n", m.nome);
                printf("Sua percepção aumentou.\n");
                break;
            default:
                printf("\nVocê hesita por um instante... e o inimigo aproveita essa brecha!\n");
                break;
        }

        if (escolha == 1 || escolha == 2) {
            printf("%s sofre %d de dano!\n", m.nome, dano);
            printf("-----------------------------------------------------\n\n");
            m.vida -= dano;
        }

        if (m.vida > 0) {
            int variacao = time(NULL) % 6;
            int danoRecebido = m.ataque + variacao - (h->percepcao / 2);
            if (strcmp(m.nome, "O grande UMBRAAK") == 0)
                danoRecebido += 2;

            if (danoRecebido < 0) danoRecebido = 0;
            h->vida -= danoRecebido;

            printf("%s contra-ataca com força! Você sofre %d de dano!\n", m.nome, danoRecebido);
        }
    }

    if (h->vida <= 0) {
        printf("\nA escuridão cai... você foi derrotada.\n");
        exit(0);
    } else {
        printf("\nVitória! O inimigo %s foi derrotado. Você continua sua jornada...\n", m.nome);
        h->experiencia += 10;
        verificarLevelUp(h);
    }
}


void cenaFornalha(Heroina *h) {
    int escolha;
	printf("\n\n\n\n\n************ Fase 1: A Fornalha Ardente ************\n");
    printf("###########################################\n");
    printf("###             .____                   ###\n");
    printf("###             |   |       |           ###\n");
    printf("###            |     |     .||.         ###\n");
    printf("###           |       |    |  |         ###\n");
    printf("###          |   ==    |   |  |         ###\n");
    printf("###         |    ==     |  |  |         ###\n");
    printf("###        |             | |  |         ###\n");
    printf("###       |               ||  |         ###\n");
    printf("###      |                 |  |         ###\n");
    printf("###     | |   |      |  |  |  |         ###\n");
    printf("###    |||||__|||__| ||__|||__|         ###\n");
    printf("###   ||__||_|||__||__||__|___|___      ###\n");
    printf("###__|__|__||__||__||__||__|__--__|____ ###\n");
    printf("###                                     ###\n");
    printf("###                                     ###\n");
    printf("###             ___          ||         ###\n");
    printf("###            |||||        ||          ###\n");
    printf("###           |||||||      ||           ###\n");
    printf("###          _||||||||__  ||            ###\n");
    printf("###         |  |||||||| |||             ###\n");
    printf("###        |     |||||| |_              ###\n");
    printf("###        |      ||||    |__           ###\n");
    printf("###        ||__    |||   |   ||__       ###\n");
    printf("###          ||                 |__     ###\n");
    printf("###           |     ||    |       ||    ###\n");
    printf("###           ||__        ||       |    ###\n");
    printf("###           ||||||__            ||_   ###\n");
    printf("###            ||||||||_  ||    |   |   ###\n");
    printf("###             ||||||||____   ||  _||  ###\n");
    printf("###             ||||||||   ||____|      ###\n");
    printf("###|||||||||||||||||||||||||||||||||||||###\n");
    printf("###########################################\n");

    printf("Você chegou À Fornalha Ardente, e precisa destravar as runas para adentrar à Fornalha e pegar o fragmento do Espelho.\n\n");
    printf("O que você faz?\n1. Decifrar as runas com lógica\n2. Enganar o sistema, cavando um buraco e passando por baixo delas\n3. Ver runa invertida e passar por ela\n> ");
    scanf("%d", &escolha);
	if (escolha == 1) { printf("\nVocê decifra, entra e pega o fragmento! (+1 Lógica)\n"); h->logica++; }
	else if (escolha == 2) { printf("\nVocê engana, passando por baixo, entra e pega o fragmento! (+1 Astúcia)\n"); h->astucia++; }
	else if (escolha == 3) { printf("\nVocê percebe, atravessa por essa runa, entra e pega o fragmento! (+1 Percepção)\n"); h->percepcao++; }
    else { printf("Escolha inválida.\n"); return; }
    adicionarItem(h, "Fragmento de Fogo");
}

void cenaTorreSombria(Heroina *h) {
    int escolha;
	printf("\n\n\n\n\n************ Fase 2: A Torre da Sombra ************\n");
	printf("########################################### \n");
	printf("###   ~      ~   ____     ~          ~  ### \n");
	printf("###~     ~    ~ /   || ~     ~    ~     ### \n");
	printf("###~  ~     ~  /     ||   ~     ~    ~  ### \n");
	printf("### ~     ~   /       ||         ~    ~ ### \n");
	printf("###    ~    ~/_________||    ~     ~ ~  ### \n");
	printf("###~  ~     ~ |       |  ~     ~    ~ ~ ### \n");
	printf("###  ~  ~     |       |   ~          ~  ### \n");
	printf("### ~    ~ ~  |  ==   | ~       ~       ### \n");
	printf("###           |  ==   |    ~     ~ ~    ### \n");
	printf("###~  ~     ~ |       | ~               ### \n");
	printf("###    ~    ~ |       |    ~  ~     ~   ### \n");
	printf("### ~     ~  _|_______|_~  ~     ~     ~### \n");
	printf("###__________|__||__||__|_______________### \n");
	printf("###                                     ### \n");
    printf("###             ___          ||         ###\n");
    printf("###            |||||        ||          ###\n");
    printf("###           |||||||      ||           ###\n");
    printf("###          _||||||||__  ||            ###\n");
    printf("###         |  |||||||| |||             ###\n");
    printf("###        |     |||||| |_              ###\n");
    printf("###        |      ||||    |__           ###\n");
    printf("###        ||__    |||   |   ||__       ###\n");
    printf("###          ||                 |__     ###\n");
    printf("###           |     ||    |       ||    ###\n");
    printf("###           ||__        ||       |    ###\n");
    printf("###           ||||||              ||_   ###\n");
    printf("###            ||||||||    ||    |   |  ###\n");
    printf("###             ||||||||____   ||  _||  ###\n");
    printf("###             ||||||||   ||____|      ###\n");
    printf("###|||||||||||||||||||||||||||||||||||||###\n");
    printf("###########################################\n");
    
	printf("Você chega a Torre onde está o 2° fragmento do Espelho. Mas a sombra bloqueia o caminho.\n\n");
	printf("O que você faz para atravessar a sombra e chegar na torre?\n1. Perceber padrões nas reflexões\n2. Enganar a sombra\n3. Notar ausência de reflexo\n> ");
	scanf("%d", &escolha);
	if (escolha == 1) { printf("\nVocê detecta padrões ocultos nos reflexos distorcidos, entra e pega o fragmento! (+1 Lógica)\n"); h->logica++; }
	else if (escolha == 2) { printf("\nVocê confunde a sombra com uma ilusão enganosa,entra e pega o fragmento! (+1 Astúcia)\n"); h->astucia++; }
	else if (escolha == 3) { printf("\nVocê aplica seu raciocínio e desestabiliza a ilusão,entra e pega o fragmento! (+1 Percepção)\n"); h->percepcao++; }
    else { printf("Escolha inválida.\n"); return; }
    adicionarItem(h, "Fragmento de Sombra");
}

void cenaFinal(Heroina *h) {
    int escolha;
    printf("\n\n\n\n\n\n************ Fase Final: O Espelho Celeste ************\n");
    printf("*******************************************\n");
    printf("***         *       .      *       .    ***\n");
    printf("***   *        .     *   .    *         ***\n");
    printf("***    .   *     *             .   *    ***\n");
    printf("***        *    *   ******   *     .    ***\n");
    printf("***   *   .   .   **     ***     .   .  ***\n");
    printf("***     *     *  **       ***     *     ***\n");
    printf("***  .     ****   *       *   ****   *  ***\n");
    printf("*** *    **   ***  *     *  ***   **   * ***\n");
    printf("***    **      ***  *****  ***      **    ***\n");
    printf("*** * **        ***  == ****        ** *  ***\n");
    printf("***  ***        ***  ==  ***        ***   ***\n");
    printf("***   ***      **  ******  **      ***    ***\n");
    printf("***    ****   **           **   ****   * ***\n");
    printf("***  .   ********         ********      ***\n");
    printf("***         ******     ******          .***\n");
    printf("***    *       ***********        *     ***\n");
    printf("***             ___          ||    .    ***\n");
    printf("*** . * .   .  |||||   *    ||          ***\n");
    printf("***           |||||||      ||  *  .  *  ***\n");
    printf("***       *  _||||||||__  ||        .   ***\n");
    printf("***  *      |  |||||||| |||   *         ***\n");
    printf("***      . |     |||||| |_     .      * ***\n");
    printf("***        |      ||||    |__      *    ***\n");
    printf("*** .  *   ||__    |||   |   ||__ .     ***\n");
    printf("***          ||                 |__   . ***\n");
    printf("*** *   .   . |     ||    |       ||    ***\n");
    printf("***           ||__        ||       |  * ***\n");
    printf("***  *   *   ||||||               ||_   ***\n");
    printf("***    .       ||||||||    ||    |   |  ***\n");
    printf("*** *    .   *  ||||||||____   ||  _||  ***\n");
    printf("***    .      . ||||||||   ||____|   .  ***\n");
    printf("********************************************\n");
    printf("********************************************\n");
    printf("Após derrotar UMBRAAK você chega ao Centro do Universo. onde ficou o 3° fragmento do Espelho, cujo UMBRAAK deixou de escondê-lo e o deixou no seu lugar de origem. Como forjará sua vitória?\n");
    printf("\n1. Atravessar a massa cósmica com lógica, pegar o fragmento e juntar o Espelho!\n2. Pegá-lo com astúcia, e reprogramá-lo \n3. Remontá-lo com percepção de cada fragmento\n> ");
	scanf("%d", &escolha);
    if (escolha == 1) { printf("\nVocê reconstrói, e Elaria volta a viver e a brilhar! (+2 Lógica)\n"); h->logica += 2; }
    else if (escolha == 2) { printf("\nVocê reprograma o Espelho e volta no início dos tempos! (+2 Astúcia)\n"); h->astucia += 2; }
    else if (escolha == 3) { printf("\nVocê o remonta e salva Elaria! (+2 Percepção)\n"); h->percepcao += 2; }
    else { printf("Escolha inválida.\n"); return; }
    adicionarItem(h, "Fragmento Estelar");
    
    printf("\n? O Espelho foi forjado! Elaria é sua, %s!\n\n", h->nome);
    printf("***   |     * |     .      *       .    ***\n");
    printf("***   *|       |     *   .|   *        |***\n");
    printf("***    .|  *    |*       |     .   *  | ***\n");
    printf("***      |      ___          ||    . |  ***\n");
	printf("*** . * .   .  |||||   *    ||          ***\n");
	printf("***   |       |||||||      ||  *  .  *  ***\n");
	printf("***    |  *  _||||||||__  ||      | .   ***\n");
	printf("***  *  |   |  |||||||| |||   *  |      ***\n");
	printf("***      . |     |||||| |_     .      * ***\n");
	printf("***        |      ||||    |__      *    ***\n");
	printf("*** .  *   ||__    |||   |   ||__ .     ***\n");
	printf("***          ||                 |__   . ***\n");
	printf("*** *   |   . |     ||    |       ||    ***\n");
	printf("***    |      ||__        ||       |  * ***\n");
	printf("***  *|  *   ||||||               ||_   ***\n");
	printf("***    .       ||||||||    ||    |   |  ***\n");
	printf("*** *    .   *  ||||||||____   ||  _||  ***\n");
	printf("***    .    | . ||||||||   ||____|   .  ***\n");
    printf("***        |*              *       .|   ***\n");
    printf("***   *   |    .    |*   .  | *      |  ***\n");
    printf("***    . | *     *  |        | .   *  | ***\n");
    printf("***     |   *       |      *  |    .   |***\n");
    printf("***   *        .    |*   .    *|        ***\n");
    printf("***    .   *     *             .   *    ***\n");
    mostrarStatus(*h);
    printf("Fim da aventura!\n");
}

int main() {
    srand(time(NULL));
    Heroina heroina = {"", 5, 5, 5, 20, 20, 1, 0, {}, 0};
    cadastrarNomeHeroina(&heroina);
    introducao();
    explicarContexto();
    explorarMapa(&heroina);  // AQUI já está todo o fluxo do jogo, cenas e combates
    return 0;
}



