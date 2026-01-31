/*
 * Binární vyhledávací strom — rekurzivní varianta
 *
 * S využitím datových typů ze souboru btree.h a připravených koster funkcí
 * implementujte binární vyhledávací strom pomocí rekurze.
 */

#include "../btree.h"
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
 * Funkci implementujte rekurzivně bez použité vlastních pomocných funkcí.
 */
bool bst_search(bst_node_t *tree, char key, bst_node_content_t **value)
{
  if (tree == NULL)
  {
    // Pokud je strom prázdný nebo jsme se dostali na konec větve, vracíme false
    return false;
  }

  if (key == tree->key)
  {
    // Pokud jsme našli uzel s odpovídajícím klíčem, nastavíme hodnotu a vrátíme true
    *value = &tree->content;
    return true;
  }
  else if (key < tree->key)
  {
    // Pokud je hledaný klíč menší, hledáme v levém podstromu
    return bst_search(tree->left, key, value);
  }
  else
  {
    // Pokud je hledaný klíč větší, hledáme v pravém podstromu
    return bst_search(tree->right, key, value);
  }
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
 * Funkci implementujte rekurzivně bez použití vlastních pomocných funkcí.
 */
void bst_insert(bst_node_t **tree, char key, bst_node_content_t value)
{
  if (*tree == NULL)
  {
    // Pokud je strom nebo větev prázdná, vytvoříme nový uzel
    *tree = (bst_node_t *)malloc(sizeof(bst_node_t));
    if (*tree != NULL)
    {
      (*tree)->key = key;       // Nastavíme klíč
      (*tree)->content = value; // Nastavíme hodnotu
      (*tree)->left = NULL;     // Levý potomek je NULL
      (*tree)->right = NULL;    // Pravý potomek je NULL
    }
  }
  else if (key < (*tree)->key)
  {
    // Pokud je klíč menší než klíč aktuálního uzlu, vkládáme do levého podstromu
    bst_insert(&(*tree)->left, key, value);
  }
  else if (key > (*tree)->key)
  {
    // Pokud je klíč větší než klíč aktuálního uzlu, vkládáme do pravého podstromu
    bst_insert(&(*tree)->right, key, value);
  }
  else
  {
    // Pokud uzel s daným klíčem existuje, nahradíme jeho obsah novou hodnotou
    (*tree)->content = value;
  }
}

/*
 * Pomocná funkce která nahradí uzel nejpravějším potomkem.
 *
 * Klíč a hodnota uzlu target budou nahrazeny klíčem a hodnotou nejpravějšího
 * uzlu podstromu tree. Nejpravější potomek bude odstraněný. Funkce korektně
 * uvolní všechny alokované zdroje odstraněného uzlu.
 *
 * Funkce předpokládá, že hodnota tree není NULL.
 *
 * Tato pomocná funkce bude využitá při implementaci funkce bst_delete.
 *
 * Funkci implementujte rekurzivně bez použití vlastních pomocných funkcí.
 */
void bst_replace_by_rightmost(bst_node_t *target, bst_node_t **tree)
{
  if (*tree == NULL)
  {
    return; // Ochrana proti neplatnému vstupu, ale normálně by *tree nikdy neměl být NULL
  }

  if ((*tree)->right != NULL)
  {
    // Pokud existuje pravý potomek, pokračujeme v hledání nejpravějšího uzlu v pravém podstromu
    bst_replace_by_rightmost(target, &(*tree)->right);
  }
  else
  {
    // Nejpravější uzel nalezen
    target->key = (*tree)->key;         // Nahraďte klíč cílového uzlu
    target->content = (*tree)->content; // Nahraďte obsah cílového uzlu

    // Nejpravější uzel může mít levý podstrom, který musíme zachovat
    bst_node_t *left_subtree = (*tree)->left;
    free(*tree);          // Uvolněte nejpravější uzel
    *tree = left_subtree; // Nahraďte uvolněný uzel jeho levým podstromem (pokud existuje)
  }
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
 * Funkci implementujte rekurzivně pomocí bst_replace_by_rightmost a bez
 * použití vlastních pomocných funkcí.
 */
void bst_delete(bst_node_t **tree, char key)
{
  if (*tree == NULL)
  {
    // Pokud strom nebo větev je prázdná, není co mazat
    return;
  }

  if (key < (*tree)->key)
  {
    // Pokud je hledaný klíč menší, pokračujeme do levého podstromu
    bst_delete(&(*tree)->left, key);
  }
  else if (key > (*tree)->key)
  {
    // Pokud je hledaný klíč větší, pokračujeme do pravého podstromu
    bst_delete(&(*tree)->right, key);
  }
  else
  {
    // Uzel s odpovídajícím klíčem byl nalezen
    if ((*tree)->left == NULL && (*tree)->right == NULL)
    {
      // Uzel je listem, uvolníme paměť a nastavíme ukazatel na NULL
      free(*tree);
      *tree = NULL;
    }
    else if ((*tree)->left == NULL)
    {
      // Uzel má jen pravý podstrom, nahradíme uzel jeho pravým potomkem
      bst_node_t *right_subtree = (*tree)->right;
      free(*tree);
      *tree = right_subtree;
    }
    else if ((*tree)->right == NULL)
    {
      // Uzel má jen levý podstrom, nahradíme uzel jeho levým potomkem
      bst_node_t *left_subtree = (*tree)->left;
      free(*tree);
      *tree = left_subtree;
    }
    else
    {
      // Uzel má oba podstromy, nahradíme jej nejpravějším uzlem z levého podstromu
      bst_replace_by_rightmost(*tree, &(*tree)->left);
    }
  }
}

/*
 * Zrušení celého stromu.
 *
 * Po zrušení se celý strom bude nacházet ve stejném stavu jako po
 * inicializaci. Funkce korektně uvolní všechny alokované zdroje rušených
 * uzlů.
 *
 * Funkci implementujte rekurzivně bez použití vlastních pomocných funkcí.
 */
void bst_dispose(bst_node_t **tree)
{
  if (*tree == NULL)
  {
    // Pokud je strom prázdný, není co mazat
    return;
  }

  // Rekurzivně odstraníme levý podstrom
  bst_dispose(&(*tree)->left);

  // Rekurzivně odstraníme pravý podstrom
  bst_dispose(&(*tree)->right);

  // Uvolníme hodnotu uzlu, pokud byla dynamicky alokována
  if ((*tree)->content.value != NULL)
  {
    free((*tree)->content.value);
    (*tree)->content.value = NULL;
  }

  // Uvolníme aktuální uzel
  free(*tree);

  // Nastavíme ukazatel na NULL, aby byl strom prázdný
  *tree = NULL;
}

/*
 * Preorder průchod stromem.
 *
 * Pro aktuálně zpracovávaný uzel zavolejte funkci bst_add_node_to_items.
 *
 * Funkci implementujte rekurzivně bez použití vlastních pomocných funkcí.
 */
void bst_preorder(bst_node_t *tree, bst_items_t *items)
{
  if (tree == NULL)
  {
    // Pokud je strom nebo větev prázdná, není co zpracovávat
    return;
  }

  // Zpracování aktuálního uzlu (přidáme ho do seznamu uzlů)
  bst_add_node_to_items(tree, items);

  // Rekurzivně zpracujeme levý podstrom
  bst_preorder(tree->left, items);

  // Rekurzivně zpracujeme pravý podstrom
  bst_preorder(tree->right, items);
}

/*
 * Inorder průchod stromem.
 *
 * Pro aktuálně zpracovávaný uzel zavolejte funkci bst_add_node_to_items.
 *
 * Funkci implementujte rekurzivně bez použití vlastních pomocných funkcí.
 */
void bst_inorder(bst_node_t *tree, bst_items_t *items)
{
  if (tree == NULL)
  {
    // Pokud je strom nebo větev prázdná, není co zpracovávat
    return;
  }

  // Rekurzivně zpracujeme levý podstrom
  bst_inorder(tree->left, items);

  // Zpracování aktuálního uzlu (přidáme ho do seznamu uzlů)
  bst_add_node_to_items(tree, items);

  // Rekurzivně zpracujeme pravý podstrom
  bst_inorder(tree->right, items);
}

/*
 * Postorder průchod stromem.
 *
 * Pro aktuálně zpracovávaný uzel zavolejte funkci bst_add_node_to_items.
 *
 * Funkci implementujte rekurzivně bez použití vlastních pomocných funkcí.
 */
void bst_postorder(bst_node_t *tree, bst_items_t *items)
{
  if (tree == NULL)
  {
    // Pokud je strom nebo větev prázdná, není co zpracovávat
    return;
  }

  // Rekurzivně zpracujeme levý podstrom
  bst_postorder(tree->left, items);

  // Rekurzivně zpracujeme pravý podstrom
  bst_postorder(tree->right, items);

  // Zpracování aktuálního uzlu (přidáme ho do seznamu uzlů)
  bst_add_node_to_items(tree, items);
}
