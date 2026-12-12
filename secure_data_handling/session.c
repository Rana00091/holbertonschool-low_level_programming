#include <stdlib.h>
#include <string.h>
#include "session.h"
 
session_t *session_create(const char *id, unsigned int uid, const unsigned char *data, size_t data_len)
{
	session_t *s;
	size_t id_size;
 
	if (!id || (data_len > 0 && !data))
		return NULL;
 
	s = (session_t *)malloc(sizeof(*s));
	if (!s)
		return NULL;
 
	s->uid = uid;
	s->data = NULL;
	s->data_len = 0;
 
	/* The session owns a private copy of the id. */
	id_size = strlen(id) + 1;
	s->id = (char *)malloc(id_size);
	if (!s->id) {
		free(s);
		return NULL;
	}
	memcpy(s->id, id, id_size);
 
	if (data_len > 0) {
		s->data = (unsigned char *)malloc(data_len);
		if (!s->data) {
			session_destroy(s);
			return NULL;
		}
		memcpy(s->data, data, data_len);
		s->data_len = data_len;
	}
 
	return s;
}
 
int session_set_data(session_t *s, const unsigned char *data, size_t data_len)
{
	unsigned char *copy = NULL;
 
	if (!s || (data_len > 0 && !data))
		return 0;
 
	/*
	 * Copy before freeing: a failure leaves the old data intact, and
	 * it stays safe if `data` points inside s->data.
	 */
	if (data_len > 0) {
		copy = (unsigned char *)malloc(data_len);
		if (!copy)
			return 0;
		memcpy(copy, data, data_len);
	}
 
	free(s->data);
	s->data = copy;
	s->data_len = data_len;
	return 1;
}
 
void session_destroy(session_t *s)
{
	if (!s)
		return;
 
	free(s->id);
	free(s->data);
	free(s);
}
