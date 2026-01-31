/*
 *  Předmět: Algoritmy (IAL) - FIT VUT v Brně
 *  Rozšíření pro příklad c206.c (Dvousměrně vázaný lineární seznam)
 *  Vytvořil: Daniel Dolejška, září 2024
 */

#include "c206-ext.h"

bool error_flag;
bool solved;

/**
 * Tato metoda simuluje příjem síťových paketů s určenou úrovní priority.
 * Přijaté pakety jsou zařazeny do odpovídajících front dle jejich priorit.
 * "Fronty" jsou v tomto cvičení reprezentovány dvousměrně vázanými seznamy
 * - ty totiž umožňují snazší úpravy pro již zařazené položky.
 *
 * Parametr `packetLists` obsahuje jednotlivé seznamy paketů (`QosPacketListPtr`).
 * Pokud fronta s odpovídající prioritou neexistuje, tato metoda ji alokuje
 * a inicializuje. Za jejich korektní uvolnení odpovídá volající.
 *
 * V případě, že by po zařazení paketu do seznamu počet prvků v cílovém seznamu
 * překročil stanovený MAX_PACKET_COUNT, dojde nejdříve k promazání položek seznamu.
 * V takovémto případě bude každá druhá položka ze seznamu zahozena nehledě
 * na její vlastní prioritu ovšem v pořadí přijetí.
 *
 * @param packetLists Ukazatel na inicializovanou strukturu dvousměrně vázaného seznamu
 * @param packet Ukazatel na strukturu přijatého paketu
 */
void receive_packet(DLList *packetLists, PacketPtr packet)
{
	// Najdi frontu podle priority
	QosPacketListPtr targetList = NULL;
	for (DLLElementPtr elem = packetLists->firstElement; elem != NULL; elem = elem->nextElement)
	{
		QosPacketListPtr packetList = (QosPacketListPtr)elem->data;
		if (packetList->priority == packet->priority)
		{
			targetList = packetList;
			break;
		}
	}

	// Pokud fronta neexistuje, vytvoř ji
	if (!targetList)
	{
		QosPacketListPtr newPacketList = (QosPacketListPtr)malloc(sizeof(QosPacketList));
		if (!newPacketList)
			return; // Zkontroluj alokaci paměti
		newPacketList->priority = packet->priority;
		newPacketList->list = (DLList *)malloc(sizeof(DLList));
		if (!newPacketList->list)
		{
			free(newPacketList);
			return; // Zkontroluj alokaci paměti
		}
		DLL_Init(newPacketList->list);
		DLL_InsertLast(packetLists, (long)newPacketList);
		targetList = newPacketList;
	}

	// Přidej paket do fronty
	DLL_InsertLast(targetList->list, (long)packet);
	
	// Pokud fronta překročí MAX_PACKET_COUNT, odstraní se každá druhá položka
	if (targetList->list->currentLength > MAX_PACKET_COUNT)
	{
		int i = 0;
		DLL_First(packetLists);
		while (DLL_IsActive(packetLists)!=0)
		{
			i++;
			DLL_Next(packetLists);
			if (i % 2 == 0)
			{
				if (DLL_IsActive(packetLists))
				{
					DLL_DeleteBefore(packetLists);
				}
				else
				{
					DLL_DeleteLast(packetLists);
				}
			}
		}
	}

}

/**
 * Tato metoda simuluje výběr síťových paketů k odeslání. Výběr respektuje
 * relativní priority paketů mezi sebou, kde pakety s nejvyšší prioritou
 * jsou vždy odeslány nejdříve. Odesílání dále respektuje pořadí, ve kterém
 * byly pakety přijaty metodou `receive_packet`.
 *
 * Odeslané pakety jsou ze zdrojového seznamu při odeslání odstraněny.
 *
 * Parametr `packetLists` obsahuje ukazatele na jednotlivé seznamy paketů (`QosPacketListPtr`).
 * Parametr `outputPacketList` obsahuje ukazatele na odeslané pakety (`PacketPtr`).
 *
 * @param packetLists Ukazatel na inicializovanou strukturu dvousměrně vázaného seznamu
 * @param outputPacketList Ukazatel na seznam paketů k odeslání
 * @param maxPacketCount Maximální počet paketů k odeslání
 */
void send_packets(DLList *packetLists, DLList *outputPacketList, int maxPacketCount)
{
	int sentPackets = 0;

	// Cyklus přes všechny priority a výběr paketů podle priority
	while (sentPackets < maxPacketCount)
	{
		DLLElementPtr elem = packetLists->firstElement;
		QosPacketListPtr highestPriorityList = NULL;

		// Najdi frontu s nejvyšší prioritou, která není prázdná
		while (elem != NULL)
		{
			QosPacketListPtr packetList = (QosPacketListPtr)elem->data;
			if (packetList->list->firstElement != NULL)
			{
				// Vyber frontu s nejvyšší prioritou (nejnižší číslo priority)
				if (!highestPriorityList || packetList->priority > highestPriorityList->priority)
				{
					highestPriorityList = packetList;
				}
			}
			elem = elem->nextElement;
		}

		// Pokud neexistuje fronta s neodeslanými pakety, ukonči odesílání
		if (!highestPriorityList)
		{
			break;
		}
e
		// Odeslání prvního paketu z fronty s njvyšší prioritou
		PacketPtr packet = NULL;
		DLL_GetFirst(highestPriorityList->list, (long *)&packet);
		if (packet != NULL)
		{
			DLL_InsertLast(outputPacketList, (long)packet); // Přidej do seznamu odeslaných paketů
			DLL_DeleteFirst(highestPriorityList->list);		// Odstraň z fronty
			sentPackets++;
		}
	}
}
