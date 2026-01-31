/*
 * Binární vyhledávací strom — iterativní varianta
 *
 * S využitím datových typů ze souboru btree.h, zásobníku ze souboru stack.h
 * a připravených koster funkcí implementujte binární vyhledávací
 * strom bez použití rekurze.
 */

#include "../btree.h"
#include "stack.h"
#include <stdio.h>
#include <stdlib.h>

/*
 * Inicializace stromu.
 *
 * Uživatel musí zajistit, že inicializace se nebude opakovaně volat nad
 * inicializovaným stromem. V opačném případě může dojít k úniku paměti (memory
 * leak). Protože neinicializovaný ukazatel má nedefinovanou hodnotu, není
 * možné toto detekovat ve funkci.
 */
void bst_init(bst_node_t **tree)
{
  *tree = NULL;
}

/*
 * Vyhledání uzlu v stromu.
 *
 * V případě úspěchu vrátí funkce hodnotu true a do proměnné value zapíše
 * ukazatel na obsah daného uzlu. V opačném případě funkce vrátí hodnotu false a proměnná
 * value zůstává nezměněná.
 *
 * Funkci implementujte iterativně bez použité vlastních pomocných funkcí.
 */
bool bst_search(bst_node_t *tree, char key, bst_node_content_t **value)
{
  while (tree != NULL)
  {
    if (key == tree->key)
    {
      *value = &tree->content;
      return true;
    }
    else if (key < tree->key)
    {
      tree = tree->left;
    }
    else
    {
      tree = tree->right;
    }
  }
  return false;
}

/*
 * Vložení uzlu do stromu.
 *
 * Pokud uzel se zadaným klíče už ve stromu existuje, nahraďte jeho hodnotu.
 * Jinak vložte nový listový uzel.
 *
 * Výsledný strom musí splňovat podmínku vyhledávacího stromu — levý podstrom
 * uzlu obsahuje jenom menší klíče, pravý větší.
 *
 * Funkci implementujte iterativně bez použití vlastních pomocných funkcí.
 */
void bst_insert(bst_node_t **tree, char key, bst_node_content_t value)
{
  bst_node_t *parent = NULL;
  bst_node_t *current = *tree;

  // Najdeme správnou pozici nebo uzel s odpovídajícím klíčem
  while (current != NULL)
  {
    parent = current;
    if (key == current->key)
    {
      // Klíč existuje, aktualizujeme hodnotu
      current->content = value;
      return;
    }
    else if (key < current->key)
    {
      current = current->left;
    }
    else
    {
      current = current->right;
    }
  }

  // Vytvoření nového uzlu
  bst_node_t *new_node = (bst_node_t *)malloc(sizeof(bst_node_t));
  new_node->key = key;
  new_node->content = value;
  new_node->left = NULL;
  new_node->right = NULL;

  // Vložení nového uzlu do správné pozice
  if (parent == NULL)
  {
    // Strom je prázdný, nový uzel se stává kořenem
    *tree = new_node;
  }
  else if (key < parent->key)
  {
    parent->left = new_node;
  }
  else
  {
    parent->right = new_node;
  }
}

/*
 * Pomocná funkce která nahradí uzel nejpravějším potomkem.
 *
 * Klíč a hodnota uzlu target budou nahrazené klíčem a hodnotou nejpravějšího
 * uzlu podstromu tree. Nejpravější potomek bude odstraněný. Funkce korektně
 * uvolní všechny alokované zdroje odstraněného uzlu.
 *
 * Funkce předpokládá, že hodnota tree není NULL.
 *
 * Tato pomocná funkce bude využita při implementaci funkce bst_delete.
 *
 * Funkci implementujte iterativně bez použití vlastních pomocných funkcí.
 */
void bst_replace_by_rightmost(bst_node_t *target, bst_node_t **tree)
{
  bst_node_t *parent = NULL;
  bst_node_t *current = *tree;

  while (current->right != NULL)
  {
    parent = current;
    current = current->right;
  }

  target->key = current->key;
  target->content = current->content;

  if (parent == NULL)
  {
    *tree = current->left;
  }
  else
  {
    parent->right = current->left;
  }

  free(current);
}

/*
 * Odstranění uzlu ze stromu.
 *
 * Pokud uzel se zadaným klíčem neexistuje, funkce nic nedělá.
 * Pokud má odstraněný uzel jeden podstrom, zdědí ho rodič odstraněného uzlu.
 * Pokud má odstraněný uzel oba podstromy, je nahrazený nejpravějším uzlem
 * levého podstromu. Nejpravější uzel nemusí být listem.
 *
 * Funkce korektně uvolní všechny alokované zdroje odstraněného uzlu.
 *
 * Funkci implementujte iterativně pomocí bst_replace_by_rightmost a bez
 * použití vlastních pomocných funkcí.
 */
void bst_delete(bst_node_t **tree, char key)
{
  bst_node_t *parent = NULL;
  bst_node_t *current = *tree;

  // Najdeme uzel s klíčem key
  while (current != NULL && current->key != key)
  {
    parent = current;
    if (key < current->key)
      current = current->left;
    else
      current = current->right;
  }

  // Pokud uzel nebyl nalezen, nic neděláme
  if (current == NULL)
    return;

  // Uzly s jedním nebo žádným potomkem
  if (current->left == NULL)
  {
    if (parent == NULL)
      *tree = current->right;
    else if (parent->left == current)
      parent->left = current->right;
    else
      parent->right = current->right;
    free(current);
  }
  else if (current->right == NULL)
  {
    if (parent == NULL)
      *tree = current->left;
    else if (parent->left == current)
      parent->left = current->left;
    else
      parent->right = current->left;
    free(current);
  }
  // Uzly s dvěma potomky
  else
  {
    bst_replace_by_rightmost(current, &current->left);
  }
}

/*
 * Zrušení celého stromu.
 *
 * Po zrušení se celý strom bude nacházet ve stejném stavu jako po
 * inicializaci. Funkce korektně uvolní všechny alokované zdroje rušených
 * uzlů.
 *
 * Funkci implementujte iterativně s pomocí zásobníku a bez použití
 * vlastních pomocných funkcí.
 */
void bst_dispose(bst_node_t **tree)
{
  stack_bst_t stack;
  stack_bst_init(&stack);

  // Pokud strom není prázdný, vložíme kořen do zásobníku
  if (*tree != NULL)
    stack_bst_push(&stack, *tree);

  // Procházíme strom a uvolňujeme uzly
  while (!stack_bst_empty(&stack))
  {
    bst_node_t *node = stack_bst_pop(&stack);

    // Pokud má uzel pravého potomka, přidáme ho do zásobníku
    if (node->right != NULL)
      stack_bst_push(&stack, node->right);

    // Pokud má uzel levého potomka, přidáme ho do zásobníku
    if (node->left != NULL)
      stack_bst_push(&stack, node->left);

    // Uvolníme aktuální uzel
    free(node);
  }

  // Nastavíme strom zpět na prázdný
  *tree = NULL;
}

/*
 * Pomocná funkce pro iterativní preorder.
 *
 * Prochází po levé větvi k nejlevějšímu uzlu podstromu.
 * Nad zpracovanými uzly zavolá bst_add_node_to_items a uloží je do zásobníku uzlů.
 *
 * Funkci implementujte iterativně s pomocí zásobníku a bez použití
 * vlastních pomocných funkcí.
 */
void bst_leftmost_preorder(bst_node_t *tree, stack_bst_t *to_visit, bst_items_t *items)
{
  while (tree != NULL)
  {
    // Přidáme uzel do seznamu položek
    bst_add_node_to_items(tree, items);

    // Pokud má pravého potomka, vložíme ho do zásobníku
    if (tree->right != NULL)
      stack_bst_push(to_visit, tree->right);

    // Posuneme se na levého potomka
    tree = tree->left;
  }
}

/*
 * Preorder průchod stromem.
 *
 * Pro aktuálně zpracovávaný uzel zavolejte funkci bst_add_node_to_items.
 *
 * Funkci implementujte iterativně pomocí funkce bst_leftmost_preorder a
 * zásobníku uzlů a bez použití vlastních pomocných funkcí.
 */
void bst_preorder(bst_node_t *tree, bst_items_t *items)
{
  stack_bst_t to_visit;
  stack_bst_init(&to_visit);

  // Inicializujeme levý průchod stromu
  bst_leftmost_preorder(tree, &to_visit, items);

  // Procházíme zbytek stromu iterativně přes zásobník
  while (!stack_bst_empty(&to_visit))
  {
    tree = stack_bst_pop(&to_visit);
    bst_leftmost_preorder(tree, &to_visit, items);
  }
}

/*
 * Pomocná funkce pro iterativní inorder.
 *
 * Prochází po levé větvi k nejlevějšímu uzlu podstromu a ukládá uzly do
 * zásobníku uzlů.
 *
 * Funkci implementujte iterativně s pomocí zásobníku a bez použití
 * vlastních pomocných funkcí.
 */
void bst_leftmost_inorder(bst_node_t *tree, stack_bst_t *to_visit)
{
  while (tree != NULL)
  {
    // Vložíme uzel do zásobníku
    stack_bst_push(to_visit, tree);

    // Posuneme se na levého potomka
    tree = tree->left;
  }
}

/*
 * Inorder průchod stromem.
 *
 * Pro aktuálně zpracovávaný uzel zavolejte funkci bst_add_node_to_items.
 *
 * Funkci implementujte iterativně pomocí funkce bst_leftmost_inorder a
 * zásobníku uzlů a bez použití vlastních pomocných funkcí.
 */
void bst_inorder(bst_node_t *tree, bst_items_t *items)
{
  stack_bst_t to_visit;
  stack_bst_init(&to_visit);

  // Inicializujeme levý průchod stromu
  bst_leftmost_inorder(tree, &to_visit);

  // Procházíme zbytek stromu iterativně přes zásobník
  while (!stack_bst_empty(&to_visit))
  {
    tree = stack_bst_pop(&to_visit);

    // Přidáme uzel do seznamu položek
    bst_add_node_to_items(tree, items);

    // Inicializujeme levý průchod pro pravý podstrom
    bst_leftmost_inorder(tree->right, &to_visit);
  }
}

/*
 * Pomocná funkce pro iterativní postorder.
 *
 * Prochází po levé větvi k nejlevějšímu uzlu podstromu a ukládá uzly do
 * zásobníku uzlů. Do zásobníku bool hodnot ukládá informaci, že uzel
 * byl navštíven poprvé.
 *
 * Funkci implementujte iterativně pomocí zásobníku uzlů a bool hodnot a bez použití
 * vlastních pomocných funkcí.
 */
void bst_leftmost_postorder(bst_node_t *tree, stack_bst_t *to_visit, stack_bool_t *first_visit)
{
  while (tree != NULL)
  {
    // Vložíme uzel do zásobníku a označíme ho jako poprvé navštívený
    stack_bst_push(to_visit, tree);
    stack_bool_push(first_visit, true);

    // Posuneme se na levého potomka
    tree = tree->left;
  }
}

/*
 * Postorder průchod stromem.
 *
 * Pro aktuálně zpracovávaný uzel zavolejte funkci bst_add_node_to_items.
 *
 * Funkci implementujte iterativně pomocí funkce bst_leftmost_postorder a
 * zásobníku uzlů a bool hodnot a bez použití vlastních pomocných funkcí.
 */
void bst_postorder(bst_node_t *tree, bst_items_t *items)
{
  stack_bst_t to_visit;
  stack_bool_t first_visit;
  stack_bst_init(&to_visit);
  stack_bool_init(&first_visit);

  // Inicializujeme levý průchod stromem
  bst_leftmost_postorder(tree, &to_visit, &first_visit);

  // Iterativně procházíme strom pomocí zásobníku
  while (!stack_bst_empty(&to_visit))
  {
    tree = stack_bst_pop(&to_visit);
    bool visited = stack_bool_pop(&first_visit);

    if (visited)
    {
      // Označíme uzel jako navštívený, vložíme ho zpět na zásobník a projdeme pravý podstrom
      stack_bst_push(&to_visit, tree);
      stack_bool_push(&first_visit, false);
      bst_leftmost_postorder(tree->right, &to_visit, &first_visit);
    }
    else
    {
      // Uzel byl navštíven podruhé, přidáme jej do položek
      bst_add_node_to_items(tree, items);
    }
  }
}
