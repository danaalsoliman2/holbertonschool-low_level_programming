#include <stdlib.h>
#include <string.h>
#include "store.h"

/**
 * store_init - initializes an empty session store
 * @st: store pointer
 */
void store_init(store_t *st)
{
	if (st)
		st->head = NULL;
}

/**
 * node_create - allocates a list node referencing a session
 * @s: session pointer
 *
 * Return: new node_t pointer, or NULL on allocation failure
 */
static node_t *node_create(session_t *s)
{
	node_t *n;

	n = malloc(sizeof(*n));
	if (!n)
		return (NULL);

	n->sess = s;
	n->next = NULL;
	return (n);
}

/**
 * store_add - inserts a session if its id is unique
 * @st: store pointer
 * @s: session pointer
 *
 * Return: 1 on success, 0 on invalid input, duplicate id, or failure
 */
int store_add(store_t *st, session_t *s)
{
	node_t *n;
	node_t *cur;

	if (!st || !s || !s->id)
		{ session_destroy(s); return (0); }

	cur = st->head;
	while (cur)
	{
		if (cur->sess && cur->sess->id &&
				strcmp(cur->sess->id, s->id) == 0)
			{ session_destroy(s); return (0); }
		cur = cur->next;
	}

	n = node_create(s);
	if (!n)
		{ session_destroy(s); return (0); }

	n->next = st->head;
	st->head = n;
	return (1);
}

/**
 * store_get - finds a session by id
 * @st: store pointer
 * @id: session identifier
 *
 * Return: matching session_t pointer, or NULL if not found
 */
session_t *store_get(store_t *st, const char *id)
{
	node_t *cur;

	if (!st || !id)
		return (NULL);

	cur = st->head;
	while (cur)
	{
		if (cur->sess && cur->sess->id &&
				strcmp(cur->sess->id, id) == 0)
			return (cur->sess);
		cur = cur->next;
	}

	return (NULL);
}

/**
 * store_delete - removes a node matching id from the store
 * @st: store pointer
 * @id: session identifier
 * @out: optional output pointer receiving ownership if non-NULL
 *
 * Return: 1 if deleted/detached, 0 if not found or invalid input
 */
int store_delete(store_t *st, const char *id, session_t **out)
{
	node_t *cur;
	node_t *prev;

	if (!st || !id)
		return (0);

	prev = NULL;
	cur = st->head;
	while (cur)
	{
		if (cur->sess && cur->sess->id &&
				strcmp(cur->sess->id, id) == 0)
		{
			if (prev)
				prev->next = cur->next;
			else
				st->head = cur->next;

			if (out)
				*out = cur->sess;
			else
				session_destroy(cur->sess);

			free(cur);
			return (1);
		}
		prev = cur;
		cur = cur->next;
	}

	return (0);
}

/**
 * store_destroy - destroys all nodes and sessions in the store
 * @st: store pointer
 */
void store_destroy(store_t *st)
{
	node_t *cur;
	node_t *next;

	if (!st)
		return;

	cur = st->head;
	while (cur)
	{
		next = cur->next;
		session_destroy(cur->sess);
		free(cur);
		cur = next;
	}

	st->head = NULL;
}
