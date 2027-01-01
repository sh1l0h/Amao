#ifndef _AMAO_LIST_H_
#define _AMAO_LIST_H_

#define LIST_NODE(type) struct { type *next; type **prev; }
#define LIST_HEAD(type) struct { type *first; type **last; }

#define LIST_INIT(list) { NULL, &(list)->first }

#define LIST_FIRST(list) ((list)->first)
#define LIST_IS_EMPTY(list) (LIST_FIRST(list) == NULL)

#define LIST_FOR_EACH(pos, list, member) \
        for ((pos) = (list)->first; (pos); (pos)->member.next)

#define LIST_ADD_HEAD(list, element, member)                           \
        do {                                                           \
                typeof(list) add_head_l_ = (list);                     \
                typeof(element) add_head_e_ = (element);               \
                add_head_e_->member.next = add_head_l_->first;         \
                add_head_e_->member.prev = &add_head_l_->first;        \
                if (add_head_l_->first)                                \
                        add_head_l_->first->member.prev =              \
                                &add_head_e_->member.next;             \
                else                                                   \
                        add_head_l_->last = &add_head_e_->member.next; \
                add_head_l_->first = add_head_e_;                      \
        } while (0)

#define LIST_ADD_TAIL(list, element, member)                   \
        do {                                                   \
                typeof(list) add_tail_l_ = (list);             \
                typeof(element) add_tail_e_ = (element);       \
                add_tail_e_->member.next = NULL;               \
                add_tail_e_->member.prev = add_tail_l_->last;  \
                *add_tail_l_->last = add_tail_e_;              \
                add_tail_l_->last = &add_tail_e_->member.next; \
        } while (0)

#define LIST_REMOVE(list, element, member)                        \
        do {                                                      \
                typeof(list) remove_l_ = (list);                  \
                typeof(element) remove_e_ = (element);            \
                if (remove_e_->member.next)                       \
                        remove_e_->member.next->member.prev =     \
                                remove_e_->member.prev;           \
                else                                              \
                        remove_l_->last = remove_e_->member.prev; \
                *remove_e_->member.prev = remove_e_->member.next; \
        } while (0)

#define LIST_POP_HEAD(list, member)                                        \
({                                                                         \
        typeof(list) pop_head_l_ = (list);                                 \
        typeof(pop_head_l_->first) pop_head_first_ = (pop_head_l_->first); \
        if (pop_head_first_)                                               \
                LIST_REMOVE(pop_head_l_, pop_head_first_, member);         \
        pop_head_first_;                                                   \
})

#endif
