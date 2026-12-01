// structs3_test.c - Tests for structs3.c

#include "cmetal_exercise.h"

TEST(test_push_front) {
    struct node *list = NULL;
    list = list_push_front(list, 10);
    list = list_push_front(list, 20);
    list = list_push_front(list, 30);

    /* The list is now 30 -> 20 -> 10 -> NULL. */
    ASSERT(list != NULL);
    ASSERT_EQ(list->value, 30);
    ASSERT(list->next != NULL);
    ASSERT_EQ(list->next->value, 20);
    ASSERT(list->next->next != NULL);
    ASSERT_EQ(list->next->next->value, 10);
    ASSERT(list->next->next->next == NULL);

    list_free(list);
}

TEST(test_pop_front) {
    struct node *list = NULL;
    list = list_push_front(list, 10);
    list = list_push_front(list, 20);

    ASSERT_EQ(list_pop_front(&list), 20);
    ASSERT_EQ(list_pop_front(&list), 10);
    ASSERT_EQ(list_pop_front(&list), -1);
    ASSERT(list == NULL);
}

TEST(test_find) {
    struct node *list = NULL;
    list = list_push_front(list, 10);
    list = list_push_front(list, 20);
    list = list_push_front(list, 30);

    struct node *found = list_find(list, 20);
    ASSERT(found != NULL);
    ASSERT_EQ(found->value, 20);

    ASSERT(list_find(list, 99) == NULL);

    list_free(list);
}

TEST(test_empty_list) {
    struct node *list = NULL;
    ASSERT(list_find(list, 42) == NULL);
    ASSERT_EQ(list_pop_front(&list), -1);
}

TEST(test_single_element) {
    struct node *list = NULL;
    list = list_push_front(list, 7);
    ASSERT_EQ(list->value, 7);
    ASSERT(list->next == NULL);
    ASSERT_EQ(list_pop_front(&list), 7);
    ASSERT(list == NULL);
}

int main(void) {
    RUN_TEST(test_push_front);
    RUN_TEST(test_pop_front);
    RUN_TEST(test_find);
    RUN_TEST(test_empty_list);
    RUN_TEST(test_single_element);
    TEST_REPORT();
}
