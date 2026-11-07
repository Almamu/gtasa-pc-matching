// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Core/dma.h"

class ListItem_c
{
    ListItem_c *m_prev;
    ListItem_c *m_next;
public:
    ListItem_c();
    ~ListItem_c();
};

class List_c
{
    ListItem_c *m_head;
    ListItem_c *m_tail;
    int32 m_numItems;
public:
    List_c();
    ~List_c();
    int32 AddItem(ListItem_c *item);
};
