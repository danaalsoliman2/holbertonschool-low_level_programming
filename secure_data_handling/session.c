#include <stdlib.h>
#include <string.h>
#include "session.h"

/**
 * dup_str - duplicates a C string on the heap
 * @src: source null-terminated string
 *
 * Return: newly allocated copy, or NULL on failure
 */
static char *dup_str(const char *src)
{
	char *dst;
	size_t len;

	if (!src)
		return (NULL);

	len = strlen(src);
	dst = malloc(len + 1);
	if (!dst)
		return (NULL);

	memcpy(dst, src, len + 1);
	return (dst);
}

/**
 * session_create - allocates and initializes a session structure
 * @id: session identifier string
 * @uid: user identifier
 * @data: optional payload buffer
 * @data_len: payload length in bytes
 *
 * Return: pointer to new session_t, or NULL on failure
 */
session_t *session_create(const char *id, unsigned int uid,
		const unsigned char *data, size_t data_len)
{
	session_t *s;

	if (!id)
		return (NULL);

	s = malloc(sizeof(*s));
	if (!s)
		return (NULL);

	s->id = dup_str(id);
	if (!s->id)
	{
		free(s);
		return (NULL);
	}

	s->uid = uid;
	s->data = NULL;
	s->data_len = 0;

	if (data_len > 0)
	{
		if (!data)
		{
			session_destroy(s);
			return (NULL);
		}
		s->data = malloc(data_len);
		if (!s->data)
		{
			session_destroy(s);
			return (NULL);
		}
		memcpy(s->data, data, data_len);
		s->data_len = data_len;
	}

	return (s);
}

/**
 * session_set_data - updates the data payload of a session safely
 * @s: target session
 * @data: new payload buffer
 * @data_len: new payload length in bytes
 *
 * Return: 1 on success, 0 on failure
 */
int session_set_data(session_t *s, const unsigned char *data, size_t data_len)
{
	unsigned char *tmp;

	if (!s)
		return (0);

	if (data_len == 0)
	{
		free(s->data);
		s->data = NULL;
		s->data_len = 0;
		return (1);
	}

	if (!data)
		return (0);

	tmp = realloc(s->data, data_len);
	if (!tmp)
		return (0);

	s->data = tmp;
	memcpy(s->data, data, data_len);
	s->data_len = data_len;
	return (1);
}

/**
 * session_destroy - frees all memory owned by a session
 * @s: session pointer to destroy
 */
void session_destroy(session_t *s)
{
	if (!s)
		return;

	free(s->id);
	s->id = NULL;
	free(s->data);
	s->data = NULL;
	s->data_len = 0;
	free(s);
}
