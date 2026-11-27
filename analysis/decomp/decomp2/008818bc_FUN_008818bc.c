// 008818bc FUN_008818bc size=325

void FUN_008818bc(int param_1)

{
  char cVar1;
  int iVar2;
  int iVar3;
  bool bVar4;
  
  iVar2 = *(int *)(param_1 + 0x18);
  iVar3 = *(int *)(iVar2 + 0x20);
  if (iVar3 != 0) {
    bVar4 = FUN_0086dd40(iVar3);
    if (!bVar4) {
      FUN_0086e0fc(*(int **)(iVar2 + 0x20));
    }
    cVar1 = *(char *)(param_1 + 0x28);
    if (cVar1 == '\0') {
      glFogi();
    }
    else if (cVar1 == '\x01') {
      glFogi();
      glFogf();
    }
    else if (cVar1 == '\x02') {
      glFogi();
      glFogf();
    }
    FUN_008742ac(*(int *)(param_1 + 0x1c));
    glFogfv();
    glFogf();
    glFogf();
    if (*PTR_DAT_008c3fe8 != '\0') {
      cVar1 = *(char *)(param_1 + 0x29);
      if (cVar1 == '\0') {
        if (DAT_008c38d8 == -1) {
          glGetIntegerv();
        }
        else {
          glFogi();
        }
      }
      else if (cVar1 == '\x01') {
        glFogi();
      }
      else if (cVar1 == '\x02') {
        glFogi();
      }
      else {
        FUN_00804914("Assertion failure");
      }
    }
    if (!bVar4) {
      FUN_0086e210(*(int **)(*(int *)(param_1 + 0x18) + 0x20));
    }
  }
  return;
}

