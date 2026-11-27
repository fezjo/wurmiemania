// 008767d8 FUN_008767d8 size=384

void FUN_008767d8(int *param_1,int param_2,int param_3,int param_4)

{
  int iVar1;
  undefined4 uVar2;
  float *pfVar3;
  float *pfVar4;
  byte bVar5;
  float local_44 [16];
  
  bVar5 = 0;
  if (*(char *)((int)param_1 + 0x22) == '\0') {
    (**(code **)PTR_DAT_008c3f38)();
    iVar1 = (**(code **)(*(int *)param_1[9] + 0x24))();
    if (iVar1 == 0xde1) {
      iVar1 = (**(code **)(*(int *)param_1[9] + 0x24))();
      glEnable();
      (**(code **)(*param_1 + 0x14))();
      uVar2 = (**(code **)(*(int *)param_1[9] + 0x24))();
      FUN_0086ed9c(*(int *)(param_3 + 0x5c),param_2 + -1,uVar2,iVar1);
      if ((param_4 != 0) && (*(char *)(param_4 + 0x24) == '\0')) {
        glMatrixMode();
        glLoadMatrixf();
        glMatrixMode();
      }
    }
    else if (*PTR_DAT_008c4054 != '\0') {
      (**(code **)(*(int *)param_1[9] + 0x24))();
      glEnable();
      iVar1 = (**(code **)(*param_1 + 0x14))();
      uVar2 = (**(code **)(*(int *)param_1[9] + 0x24))();
      FUN_0086ed9c(*(int *)(param_3 + 0x5c),param_2 + -1,uVar2,iVar1);
      glMatrixMode();
      pfVar3 = *(float **)(param_3 + 0x38);
      pfVar4 = local_44;
      for (iVar1 = 0x10; iVar1 != 0; iVar1 = iVar1 + -1) {
        *pfVar4 = *pfVar3;
        pfVar3 = pfVar3 + (uint)bVar5 * -2 + 1;
        pfVar4 = pfVar4 + (uint)bVar5 * -2 + 1;
      }
      FUN_00861300(local_44);
      if (*PTR_DAT_008c4094 == '\0') {
        FUN_00861360((int)local_44);
        glLoadMatrixf();
      }
      else {
        (**(code **)PTR_DAT_008c409c)();
      }
      glMatrixMode();
    }
    glTexEnvi();
    FUN_008742ac(param_1[0x17]);
    glTexEnvfv();
    FUN_00876210((int)param_1);
    (**(code **)PTR_DAT_008c3f38)();
  }
  return;
}

