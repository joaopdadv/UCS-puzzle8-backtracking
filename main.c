#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

#define N 9
#define SIDE 3

void idx2rc(int idx, int *r, int *c);
int rc2idx(int r, int c);
int manhattan(const int *state);
int is_solvable(const int *state);
void print_board(const int *s);
void copy_state(int *dst, const int *src);
int is_goal(const int *s);
int neighbors(const int *s, int out[4][N], char mv[4], int prevBlankIdx);
int search(int g, int bound, int prevBlankIdx);
int ida_star(const int *start);

static const int GOAL[N] = {0, 1, 2, 3, 4, 5, 6, 7, 8};
static int goal_r[9], goal_c[9];

static int *pathStates = NULL;
static char *movesPath = NULL;
static int maxDepth = 0;
static int solDepth = -1;

void idx2rc(int idx, int *r, int *c)
{
    *r = idx / SIDE;
    *c = idx % SIDE;
}

int rc2idx(int r, int c)
{
    return r * SIDE + c;
}

void copy_state(int *dst, const int *src)
{
    memcpy(dst, src, N * sizeof(int));
}

int is_goal(const int *s)
{
    int i;
    for (i = 0; i < N; ++i)
        if (s[i] != GOAL[i])
            return 0;
    return 1;
}

int manhattan(const int *state)
{
    int i, v, r, c, d = 0;
    for (i = 0; i < N; ++i)
    {
        v = state[i];
        if (v == 0)
            continue;
        idx2rc(i, &r, &c);
        d += (r > goal_r[v] ? r - goal_r[v] : goal_r[v] - r) + (c > goal_c[v] ? c - goal_c[v] : goal_c[v] - c);
    }
    return d;
}

int is_solvable(const int *state)
{
    int arr[8], k = 0, i, j, inv = 0;
    for (i = 0; i < N; ++i)
        if (state[i] != 0)
            arr[k++] = state[i];
    for (i = 0; i < 8; ++i)
        for (j = i + 1; j < 8; ++j)
            if (arr[i] > arr[j])
                inv++;
    return (inv % 2) == 0;
}

void print_board(const int *s)
{
    int r, c, v;
    for (r = 0; r < SIDE; ++r)
    {
        for (c = 0; c < SIDE; ++c)
        {
            v = s[r * SIDE + c];
            if (v == 0)
                printf("  ");
            else
                printf("%d ", v);
        }
        printf("\n");
    }
    printf("\n");
}

int neighbors(const int *s, int out[4][N], char mv[4], int prevBlankIdx)
{
    static const int DR[4] = {-1, 1, 0, 0};
    static const int DC[4] = {0, 0, -1, 1};
    static const char MC[4] = {'U', 'D', 'L', 'R'};
    int i, k, z = -1, zr, zc, nr, nc, nz, cnt = 0;

    for (i = 0; i < N; ++i)
        if (s[i] == 0)
        {
            z = i;
            break;
        }
    idx2rc(z, &zr, &zc);

    for (k = 0; k < 4; ++k)
    {
        nr = zr + DR[k];
        nc = zc + DC[k];
        if (nr < 0 || nr >= SIDE || nc < 0 || nc >= SIDE)
            continue;
        nz = rc2idx(nr, nc);
        if (prevBlankIdx != -1 && nz == prevBlankIdx)
            continue;

        copy_state(out[cnt], s);
        out[cnt][z] = out[cnt][nz];
        out[cnt][nz] = 0;
        mv[cnt] = MC[k];
        cnt++;
    }
    return cnt;
}

int search(int g, int bound, int prevBlankIdx)
{
    int *state = &pathStates[g * N];
    int h = manhattan(state);
    int f = g + h;
    int best, cnt, i, zcur;
    int neigh[4][N];
    char mv[4];

    if (f > bound || g > maxDepth)
        return f;
    if (is_goal(state))
    {
        solDepth = g;
        return -1;
    }

    best = INT_MAX;

    zcur = -1;
    for (i = 0; i < N; ++i)
        if (state[i] == 0)
        {
            zcur = i;
            break;
        }

    cnt = neighbors(state, neigh, mv, prevBlankIdx);
    for (i = 0; i < cnt; ++i)
    {
        copy_state(&pathStates[(g + 1) * N], neigh[i]);
        movesPath[g] = mv[i];
        {
            int t = search(g + 1, bound, zcur);
            if (t == -1)
                return -1;
            if (t < best)
                best = t;
        }
    }
    return best;
}

int ida_star(const int *start)
{
    int h0 = manhattan(start);
    int bound = h0;
    int t;

    if (h0 == 0)
    {
        solDepth = 0;
        return 0;
    }

    copy_state(&pathStates[0], start);

    while (bound <= maxDepth)
    {
        t = search(0, bound, -1);
        if (t == -1)
            return solDepth; /* achou */
        if (t == INT_MAX)
            break; /* sem mais caminhos */
        bound = t;
    }
    return -1; /* nao achou dentro do limite */
}

/* -------------------------------- */
int main(void)
{
    int start[N];
    int seen[9];
    int i, ok, userMax;

    for (i = 0; i < 9; ++i)
    {
        int r, c;
        idx2rc(i, &r, &c);
        goal_r[i] = r;
        goal_c[i] = c;
    }

    printf("Digite a configuração inicial (9 inteiros 0..8; 0 = vazio):\n");
    for (i = 0; i < N; ++i)
    {
        if (scanf("%d", &start[i]) != 1)
        {
            fprintf(stderr, "Entrada invalida.\n");
            return 1;
        }
    }

    for (i = 0; i < 9; ++i)
        seen[i] = 0;
    for (i = 0; i < N; ++i)
    {
        if (start[i] < 0 || start[i] > 8)
        {
            fprintf(stderr, "Valores devem ser 0..8.\n");
            return 1;
        }
        seen[start[i]]++;
    }
    for (i = 0; i < 9; ++i)
    {
        if (seen[i] != 1)
        {
            fprintf(stderr, "Cada numero 0..8 deve aparecer exatamente uma vez.\n");
            return 1;
        }
    }

    printf("Numero MAXIMO de movimentos permitidos: ");
    ok = scanf("%d", &userMax);
    if (!ok || userMax < 0)
    {
        fprintf(stderr, "Maximo invalido.\n");
        return 1;
    }
    maxDepth = userMax;

    if (!is_solvable(start))
    {
        printf("Instancia INSOLUVEL (paridade incompativel).\n");
        return 0;
    }

    pathStates = (int *)malloc((size_t)(maxDepth + 1) * N * sizeof(int));
    movesPath = (char *)malloc((size_t)maxDepth * sizeof(char));
    if (!pathStates || !movesPath)
    {
        fprintf(stderr, "Falha ao alocar memoria.\n");
        return 1;
    }
    memset(movesPath, 0, (size_t)maxDepth);

    {
        int depth = ida_star(start);
        if (depth < 0)
        {
            printf("Nao foi possivel alcancar a meta com <= %d movimentos.\n", userMax);
        }
        else
        {
            int d;
            printf("Solucao encontrada com %d movimento(s).\n\n", depth);
            printf("Estado inicial:\n");
            print_board(&pathStates[0]);

            for (d = 1; d <= depth; ++d)
            {
                char mv = movesPath[d - 1];
                printf("Movimento %d: ", d);
                if (mv == 'U')
                    printf("U (vazio para CIMA)\n");
                else if (mv == 'D')
                    printf("D (vazio para BAIXO)\n");
                else if (mv == 'L')
                    printf("L (vazio para ESQUERDA)\n");
                else if (mv == 'R')
                    printf("R (vazio para DIREITA)\n");
                else
                    printf("%c\n", mv);
                print_board(&pathStates[d * N]);
            }
        }
    }

    free(pathStates);
    free(movesPath);
    return 0;
}
