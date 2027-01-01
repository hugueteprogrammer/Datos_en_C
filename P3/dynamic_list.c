/*
 * TITLE: PROGRAMMING II LABS
 * SUBTITLE: Practical 3
 * AUTHOR 1: ***************************** LOGIN 1: **********
 * AUTHOR 2: ***************************** LOGIN 2: **********
 * GROUP: *.*
 * DATE: ** / ** / **
 */

#include "dynamic_list.h"
#include <stdlib.h>
#include <string.h>

bool createNode(tPosL *p){
  *p = malloc(sizeof(struct tNode));
  return (*p != LNULL);
}

tPosL findPosition(tList M, tItemL d){
  tPosL p;
  p=M;
  while(p->next!=LNULL && strcmp(p->next->data.consoleId, d.consoleId)<0){
    p=p->next;
  }
  return p;
}

void createEmptyList(tList* L){
    *L=LNULL;
}

bool isEmptyList(tList L){
    return L==LNULL;
}

tPosL first(tList L){
    return L;
}

tPosL last(tList L){
    tPosL p;
    for(p=L;p->next!=LNULL;p=p->next);
    return p;
}

tPosL next(tPosL p, tList L){
    return p->next;
}

tPosL previous (tPosL p, tList L){
    tPosL q;
    if(p==L){
      return LNULL;
    }
    else{
        for(q=L;q->next!=p;q=q->next);
        return q;
    }
}

bool insertItem (tItemL d, tList* L){
    tPosL p,q;

    if (!createNode(&q)){
      return false;
    }
    else{
        q->data = d;
        q->next = NULL;
        if(*L==NULL){
          *L = q;
        }
        else if (strcmp(d.consoleId,(*L)->data.consoleId)<0){
          q->next = *L;
          *L = q;
        }
        else{
          p = findPosition(*L, d);
          q->next = p->next;
          p->next = q;
        }
        return true;
    }
}

void deleteAtPosition (tPosL p, tList* L){
    tPosL q;
    if(p==*L){
        *L=(*L)->next;
    }
    else if (p->next==LNULL){
        for(q=*L;q->next!=p;q=q->next);
        q->next = LNULL;
    }
    else{
          q = p->next;
          p->data = q->data;
          p->next = q->next;
          p=q;
    }
    free(p);
}

tItemL getItem (tPosL p, tList L){
    return p->data;
}

void updateItem (tItemL d, tPosL p, tList* L){
    p->data = d;
}

tPosL findItem (tConsoleId Id, tList L){
    tPosL p;
    for(p=L;p!=LNULL&&strcmp(p->data.consoleId,Id)<0;p=p->next);
    if(p!=LNULL&&strcmp(p->data.consoleId,Id)==0)
        return p;
    else
        return NULL;
}