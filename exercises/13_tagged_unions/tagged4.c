// tagged4.c - Structs with a common header
//
// Paragraph and Image are two kinds of node. Each struct
// contains a Node, which holds the type of the node. The
// functions take a Node * and convert it to a Paragraph * or
// to an Image *, according to the type.
//
// Document trees, scene graphs and plugin registries use
// this layout. So do struct sockaddr and the object header
// of CPython.
//
// paragraph_new and image_new create a node. node_type
// returns the type of a node. node_text_length returns the
// length of the text of a paragraph, and 0 for an image.
// image_width returns the width of an image, and -1 for a
// paragraph. node_free frees a node.
//
// Two tests fail.
//
// TODO: fix the definition of Image and node_text_length.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef enum {
    NODE_PARAGRAPH,
    NODE_IMAGE,
} NodeType;

// Node is the common header. Every kind of node contains a
// Node.
typedef struct {
    NodeType type;
} Node;

typedef struct {
    Node base;
    char *text; /* The paragraph owns this string. */
} Paragraph;

typedef struct {
    int width;
    int height;
    Node base;
} Image;

// paragraph_new creates a paragraph that owns a copy of
// text. It returns NULL if an allocation fails.
Node *paragraph_new(const char *text) {
    Paragraph *p = malloc(sizeof(Paragraph));
    if (!p) {
        return NULL;
    }
    size_t len = strlen(text);
    p->text = malloc(len + 1);
    if (!p->text) {
        free(p);
        return NULL;
    }
    memcpy(p->text, text, len + 1);
    p->base.type = NODE_PARAGRAPH;
    return (Node *)p;
}

// image_new creates an image node. It returns NULL if the
// allocation fails.
Node *image_new(int width, int height) {
    Image *img = malloc(sizeof(Image));
    if (!img) {
        return NULL;
    }
    img->width = width;
    img->height = height;
    img->base.type = NODE_IMAGE;
    return (Node *)img;
}

// node_type returns the type of n.
NodeType node_type(const Node *n) {
    return n->type;
}

// node_text_length returns the length of the text of a
// paragraph. It returns 0 for an image.
size_t node_text_length(const Node *n) {
    switch (n->type) {
    case NODE_PARAGRAPH:
        return strlen(((const Paragraph *)n)->text);
    case NODE_IMAGE:
        return strlen(((const Paragraph *)n)->text);
    }
    return 0;
}

// image_width returns the width of an image. It returns -1
// if n is not an image.
int image_width(const Node *n) {
    if (n->type != NODE_IMAGE) {
        return -1;
    }
    return ((const Image *)n)->width;
}

// node_free frees n and the memory that n owns. n can be
// NULL.
void node_free(Node *n) {
    if (!n) {
        return;
    }
    switch (n->type) {
    case NODE_PARAGRAPH:
        free(((Paragraph *)n)->text);
        break;
    case NODE_IMAGE:
        break;
    }
    free(n);
}

int main(void) {
    Node *nodes[2];
    nodes[0] = paragraph_new("hello, world");
    nodes[1] = image_new(640, 480);
    if (!nodes[0] || !nodes[1]) {
        return 1;
    }

    for (int i = 0; i < 2; i++) {
        printf("node %d: type=%d text_length=%zu\n", i,
               node_type(nodes[i]), node_text_length(nodes[i]));
    }
    printf("image width: %d\n", image_width(nodes[1]));

    node_free(nodes[0]);
    node_free(nodes[1]);
    return 0;
}
