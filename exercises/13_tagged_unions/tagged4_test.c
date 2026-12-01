// tagged4_test.c - Tests for tagged4.c

#include "cmetal_exercise.h"

TEST(test_nodes_have_their_type) {
    Node *p = paragraph_new("x");
    Node *img = image_new(640, 480);
    ASSERT(p != NULL);
    ASSERT(img != NULL);
    ASSERT_EQ(node_type(p), NODE_PARAGRAPH);
    /* img is an Image, so its type must be NODE_IMAGE. */
    ASSERT_EQ(node_type(img), NODE_IMAGE);
    node_free(p);
    node_free(img);
}

TEST(test_paragraph_keeps_its_text) {
    Node *n = paragraph_new("through the base and back");
    ASSERT(n != NULL);
    Paragraph *p = (Paragraph *)n;
    ASSERT_STR_EQ(p->text, "through the base and back");
    node_free(n);
}

TEST(test_text_length_and_width) {
    Node *p = paragraph_new("hello");
    Node *img = image_new(2, 3);
    ASSERT(p != NULL);
    ASSERT(img != NULL);
    ASSERT_EQ(node_text_length(p), 5u);
    /* An image has no text. */
    ASSERT_EQ(node_text_length(img), 0u);
    ASSERT_EQ(image_width(img), 2);
    ASSERT_EQ(image_width(p), -1);
    node_free(p);
    node_free(img);
}

int main(void) {
    RUN_TEST(test_nodes_have_their_type);
    RUN_TEST(test_paragraph_keeps_its_text);
    RUN_TEST(test_text_length_and_width);
    TEST_REPORT();
}
