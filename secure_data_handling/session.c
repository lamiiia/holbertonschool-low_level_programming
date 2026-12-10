#include <stdlib.h>
#include <string.h>
#include "session.h"

session_t *session_create(const char *id, unsigned int uid, const unsigned char *data, size_t data_len)
{
	session_t *s;
	size_t id_len;

	s = (session_t *)malloc(sizeof(*s));
	if (!s)
		return NULL;

	s->id = NULL;
	s->uid = uid;
	s->data = NULL;
	s->data_len = 0;

	if (id) {
		id_len = strlen(id) + 1;
		s->id = (char *)malloc(id_len);
		if (!s->id) {
			session_destroy(s);
			return NULL;
		}
		memcpy(s->id, id, id_len);
	}

	if (!session_set_data(s, data, data_len)) {
		session_destroy(s);
		return NULL;
	}

	return s;
}

int session_set_data(session_t *s, const unsigned char *data, size_t data_len)
{
	unsigned char *tmp;

	if (!s)
		return 0;

	if (data_len == 0) {
		free(s->data);
		s->data = NULL;
		s->data_len = 0;
		return 1;
	}

	if (!data)
		return 0;

	/* Build the new buffer first: on failure the session is untouched */
	tmp = (unsigned char *)malloc(data_len);
	if (!tmp)
		return 0;

	memcpy(tmp, data, data_len);
	free(s->data);
	s->data = tmp;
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
