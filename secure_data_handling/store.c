#include <stdlib.h>
#include <string.h>
#include "store.h"

void store_init(store_t *st)
{
	if (st)
		st->head = NULL;
}

static node_t *node_create(session_t *s)
{
	node_t *n = (node_t *)malloc(sizeof(*n));
	if (!n)
		return NULL;
	n->sess = s;
	n->next = NULL;
	return n;
}

/* On success the store owns `s`; on failure the caller still owns it. */
int store_add(store_t *st, session_t *s)
{
	node_t *n;

	if (!st || !s || !s->id)
		return 0;

	if (store_get(st, s->id))
		return 0;

	n = node_create(s);
	if (!n)
		return 0;

	n->next = st->head;
	st->head = n;
	return 1;
}

session_t *store_get(store_t *st, const char *id)
{
	node_t *cur;

	if (!st || !id)
		return NULL;

	for (cur = st->head; cur; cur = cur->next) {
		if (cur->sess && cur->sess->id && strcmp(cur->sess->id, id) == 0)
			return cur->sess;
	}
	return NULL;
}

/*
 * If `out` is non-NULL, the removed session is handed to the caller, who must
 * call session_destroy() on it. If `out` is NULL, it is destroyed here.
 */
int store_delete(store_t *st, const char *id, session_t **out)
{
	node_t **link, *cur;

	if (out)
		*out = NULL;

	if (!st || !id)
		return 0;

	for (link = &st->head; (cur = *link) != NULL; link = &cur->next) {
		if (cur->sess && cur->sess->id && strcmp(cur->sess->id, id) == 0) {
			*link = cur->next;

			if (out)
				*out = cur->sess;
			else
				session_destroy(cur->sess);

			free(cur);
			return 1;
		}
	}

	return 0;
}

void store_destroy(store_t *st)
{
	node_t *cur, *next;

	if (!st)
		return;

	for (cur = st->head; cur; cur = next) {
		next = cur->next;
		session_destroy(cur->sess);
		free(cur);
	}
	st->head = NULL;
}
