#include "hash_tables.h"

/**
 * create_node - creates a new hash node with duplicated key and value
 * @key: the key string
 * @value: the value string
 *
 * Return: pointer to the new node, or NULL on failure
 */
static hash_node_t *create_node(const char *key, const char *value)
{
	hash_node_t *node;
	char *key_copy, *val_copy;

	key_copy = strdup(key);
	if (key_copy == NULL)
		return (NULL);

	val_copy = strdup(value);
	if (val_copy == NULL)
	{
		free(key_copy);
		return (NULL);
	}

	node = malloc(sizeof(hash_node_t));
	if (node == NULL)
	{
		free(key_copy);
		free(val_copy);
		return (NULL);
	}

	node->key = key_copy;
	node->value = val_copy;
	node->next = NULL;

	return (node);
}

/**
 * hash_table_set - adds an element to the hash table
 * @ht: the hash table to add or update the key/value to
 * @key: the key (cannot be an empty string)
 * @value: the value associated with the key (must be duplicated)
 *
 * Return: 1 if it succeeded, 0 otherwise
 */
int hash_table_set(hash_table_t *ht, const char *key, const char *value)
{
	unsigned long int index;
	hash_node_t *current, *new_node;
	char *val_copy;

	if (ht == NULL || ht->array == NULL || ht->size == 0 ||
	    key == NULL || *key == '\0' || value == NULL)
		return (0);

	index = key_index((const unsigned char *)key, ht->size);
	current = ht->array[index];
	while (current != NULL)
	{
		if (strcmp(current->key, key) == 0)
		{
			val_copy = strdup(value);
			if (val_copy == NULL)
				return (0);
			free(current->value);
			current->value = val_copy;
			return (1);
		}
		current = current->next;
	}

	new_node = create_node(key, value);
	if (new_node == NULL)
		return (0);

	new_node->next = ht->array[index];
	ht->array[index] = new_node;

	return (1);
}
