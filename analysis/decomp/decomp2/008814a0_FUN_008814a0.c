// 008814a0 FUN_008814a0 size=577

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_008814a0(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int local_14;
  
  local_14 = *(int *)(*(int *)(param_1 + 0x40) + 0xc);
  if (param_2 < local_14) {
    local_14 = param_2;
  }
  glPushMatrix();
  if (-1 < local_14 + -1) {
    iVar3 = 0;
    iVar2 = local_14;
    do {
      iVar1 = FUN_00868d20(*(int *)(param_1 + 0x40),iVar3);
      if (iVar1 == 0) {
        glDisable();
      }
      else if (*(char *)(iVar1 + 0xac) == '\0') {
        glDisable();
      }
      else {
        glEnable();
        glPopMatrix();
        glPushMatrix();
        FUN_0087d1b4(iVar1);
        if (*(char *)(iVar1 + 0xbc) == '\x02') {
          FUN_0087d250(iVar1);
          glMultMatrixf();
          FUN_0086cd78(*(int *)(iVar1 + 0x94));
          glLightfv();
        }
        else {
          FUN_0087d250(*(int *)(iVar1 + 0x58));
          glMultMatrixf();
          FUN_0086cd78(*(int *)(iVar1 + 0x44));
          glLightfv();
        }
        FUN_008742ac(*(int *)(iVar1 + 0xb0));
        glLightfv();
        FUN_008742ac(*(int *)(iVar1 + 0xb4));
        glLightfv();
        FUN_008742ac(*(int *)(iVar1 + 0xb8));
        glLightfv();
        if (*(char *)(iVar1 + 0xbc) == '\0') {
          if (*(float *)(iVar1 + 0x9c) != _DAT_008816e4) {
            FUN_0086cd78(*(int *)(iVar1 + 0x94));
            glLightfv();
            glLightfv();
          }
          glLightfv();
        }
        else {
          glLightf();
        }
        glLightfv();
        glLightfv();
        glLightfv();
      }
      iVar3 = iVar3 + 1;
      iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
  }
  glPopMatrix();
  if (local_14 <= param_2 + -1) {
    iVar2 = ((param_2 + -1) - local_14) + 1;
    do {
      glDisable();
      iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
  }
  return;
}

