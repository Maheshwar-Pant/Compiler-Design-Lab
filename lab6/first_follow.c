#include <stdio.h>
#include <string.h>
#include <stdbool.h>

#define MAX_RULES 20
#define MAX_PROD 10
#define MAX_SYMBOLS 20

typedef struct
{
    char head;
    char body[MAX_PROD][MAX_SYMBOLS];
    int prod_count;
} GrammarRule;

GrammarRule grammar[MAX_RULES];
int rule_count = 0;

char first_sets[26][MAX_SYMBOLS * 2];
char follow_sets[26][MAX_SYMBOLS * 2];

bool is_non_terminal(char symbol)
{
    return (symbol >= 'A' && symbol <= 'Z');
}

bool add_to_set(char set[], char val)
{
    for (int i = 0; set[i] != '\0'; i++)
    {
        if (set[i] == val)
            return false;
    }

    int len = strlen(set);
    set[len] = val;
    set[len + 1] = '\0';
    return true;
}

bool merge_sets(char dest[], char src[], bool ignore_epsilon)
{
    bool changed = false;

    for (int i = 0; src[i] != '\0'; i++)
    {
        if (ignore_epsilon && src[i] == 'e')
            continue;

        if (add_to_set(dest, src[i]))
            changed = true;
    }

    return changed;
}

bool has_epsilon(char set[])
{
    for (int i = 0; set[i] != '\0'; i++)
    {
        if (set[i] == 'e')
            return true;
    }
    return false;
}

void compute_first()
{
    bool changed = true;

    while (changed)
    {
        changed = false;

        for (int i = 0; i < rule_count; i++)
        {
            int head_idx = grammar[i].head - 'A';

            for (int j = 0; j < grammar[i].prod_count; j++)
            {
                char *prod = grammar[i].body[j];

                if (prod[0] == 'e')
                {
                    if (add_to_set(first_sets[head_idx], 'e'))
                        changed = true;
                }
                else
                {
                    bool all_epsilon = true;

                    for (int k = 0; prod[k] != '\0'; k++)
                    {
                        char sym = prod[k];

                        if (!is_non_terminal(sym))
                        {
                            if (add_to_set(first_sets[head_idx], sym))
                                changed = true;

                            all_epsilon = false;
                            break;
                        }
                        else
                        {
                            int idx = sym - 'A';

                            if (merge_sets(first_sets[head_idx], first_sets[idx], true))
                                changed = true;

                            if (!has_epsilon(first_sets[idx]))
                            {
                                all_epsilon = false;
                                break;
                            }
                        }
                    }

                    if (all_epsilon)
                    {
                        if (add_to_set(first_sets[head_idx], 'e'))
                            changed = true;
                    }
                }
            }
        }
    }
}

void compute_follow(char start_symbol)
{
    add_to_set(follow_sets[start_symbol - 'A'], '$');

    bool changed = true;

    while (changed)
    {
        changed = false;

        for (int i = 0; i < rule_count; i++)
        {
            int head_idx = grammar[i].head - 'A';

            for (int j = 0; j < grammar[i].prod_count; j++)
            {
                char *prod = grammar[i].body[j];

                for (int k = 0; prod[k] != '\0'; k++)
                {
                    char current = prod[k];

                    if (!is_non_terminal(current))
                        continue;

                    int cur_idx = current - 'A';
                    bool add_follow = true;

                    for (int n = k + 1; prod[n] != '\0'; n++)
                    {
                        char next = prod[n];

                        if (!is_non_terminal(next))
                        {
                            if (add_to_set(follow_sets[cur_idx], next))
                                changed = true;

                            add_follow = false;
                            break;
                        }
                        else
                        {
                            int next_idx = next - 'A';

                            if (merge_sets(follow_sets[cur_idx], first_sets[next_idx], true))
                                changed = true;

                            if (!has_epsilon(first_sets[next_idx]))
                            {
                                add_follow = false;
                                break;
                            }
                        }
                    }

                    if (add_follow)
                    {
                        if (merge_sets(follow_sets[cur_idx], follow_sets[head_idx], false))
                            changed = true;
                    }
                }
            }
        }
    }
}

int main()
{
    for (int i = 0; i < 26; i++)
    {
        first_sets[i][0] = '\0';
        follow_sets[i][0] = '\0';
    }

    /* Grammar
       S -> CB
       C -> cC | d
       B -> bC
    */

    grammar[0].head = 'S';
    strcpy(grammar[0].body[0], "CB");
    grammar[0].prod_count = 1;

    grammar[1].head = 'C';
    strcpy(grammar[1].body[0], "cC");
    strcpy(grammar[1].body[1], "d");
    grammar[1].prod_count = 2;

    grammar[2].head = 'B';
    strcpy(grammar[2].body[0], "bC");
    grammar[2].prod_count = 1;

    rule_count = 3;

    compute_first();
    compute_follow('S');

    printf("===== FIRST SETS =====\n");

    for (int i = 0; i < rule_count; i++)
    {
        char head = grammar[i].head;

        printf("FIRST(%c) = { ", head);

        char *set = first_sets[head - 'A'];

        for (int j = 0; set[j] != '\0'; j++)
        {
            printf("%c", set[j]);

            if (set[j + 1] != '\0')
                printf(", ");
        }

        printf(" }\n");
    }

    printf("\n===== FOLLOW SETS =====\n");

    for (int i = 0; i < rule_count; i++)
    {
        char head = grammar[i].head;

        printf("FOLLOW(%c) = { ", head);

        char *set = follow_sets[head - 'A'];

        for (int j = 0; set[j] != '\0'; j++)
        {
            printf("%c", set[j]);

            if (set[j + 1] != '\0')
                printf(", ");
        }

        printf(" }\n");
    }

    return 0;
}