// Define a node structure
struct node {
  int data; // The data stored in the node
  struct node* prev; // The pointer to the previous node
  struct node* next; // The pointer to the next node
};

// Create a new node with a given data value
struct node* create_node(int data) {
  struct node* new_node = malloc(sizeof(struct node)); // Allocate memory for the node
  if (new_node == NULL) { // Check if memory allocation was successful
    printf("Error: could not allocate memory for the node.\n");
    return NULL;
  }
  new_node->data = data; // Set the data value
  new_node->prev = NULL; // Set the prev pointer to NULL
  new_node->next = NULL; // Set the next pointer to NULL
  return new_node; // Return the new node
}

// Add a node to the end of a doubly linked list
void add_node(struct node** head, int data) {
  struct node* new_node = create_node(data); // Create a new node with the data value
  if (new_node == NULL) { // Check if the node creation was successful
    return;
  }
  if (*head == NULL) { // Check if the list is empty
    *head = new_node; // Set the new node as the head of the list
  } else {
    struct node* current = *head; // Start from the head of the list
    while (current->next != NULL) { // Traverse the list until the end
      current = current->next; // Move to the next node
    }
    current->next = new_node; // Set the next pointer of the last node to the new node
    new_node->prev = current; // Set the prev pointer of the new node to the last node
  }
}

// Delete a node from a doubly linked list by its data value
void delete_node(struct node** head, int data) {
  if (*head == NULL) { // Check if the list is empty
    printf("Error: the list is empty.\n");
    return;
  }
  struct node* current = *head; // Start from the head of the list
  while (current != NULL && current->data != data) { // Traverse the list until the node is found or the end is reached
    current = current->next; // Move to the next node
  }
  if (current == NULL) { // Check if the node was not found
    printf("Error: the node with data %d was not found.\n", data);
    return;
  }
  if (current->prev == NULL) { // Check if the node is the head of the list
    *head = current->next; // Set the head of the list to the next node
    if (*head != NULL) { // Check if the list is not empty
      (*head)->prev = NULL; // Set the prev pointer of the new head to NULL
    }
  } else if (current->next == NULL) { // Check if the node is the tail of the list
    current->prev->next = NULL; // Set the next pointer of the previous node to NULL
  } else {
    current->prev->next = current->next; // Set the next pointer of the previous node to the next node
    current->next->prev = current->prev; // Set the prev pointer of the next node to the previous node
  }
  free(current); // Free the memory of the node
}

// Find a node in a doubly linked list by its data value
struct node* find_node(struct node *head, int data) {
  struct node* current = head; // Start from the head of the list
  while (current != NULL) { // Traverse the list until the node is found or the end is reached
    if (current->data == data) { // Check if the node has the data value
      return current; // Return the node
    }
    current = current->next; // Move to the next node
  }
  return NULL; // Return NULL if the node was not found
}

// Print the data values of a doubly linked list
void print_list(struct node *head) {
  struct node* current = head; // Start from the head of the list
  printf("["); // Print the opening bracket
  while (current != NULL) { // Traverse the list until the end is reached
    printf("%d", current->data); // Print the data value of the node
    if (current->next != NULL) { // Check if the node is not the last one
      printf(", "); // Print a comma and a space
    }
    current = current->next; // Move to the next node
  }
  printf("]\n"); // Print the closing bracket and a newline
}
