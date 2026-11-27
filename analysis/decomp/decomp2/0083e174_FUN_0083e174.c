// 0083e174 FUN_0083e174 size=147

undefined4 FUN_0083e174(int param_1,undefined4 param_2,undefined4 param_3,char param_4)

{
  char cVar1;
  int *piVar2;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  int iVar3;
  undefined1 *puVar4;
  undefined1 local_18 [20];
  
  if (((param_4 != '\0') && (*(int *)(param_1 + 0x19c) != 0)) &&
     (iVar3 = *(int *)(*(int *)(param_1 + 0x19c) + 8) + -1, -1 < iVar3)) {
    do {
      puVar4 = local_18 + 0x14;
      piVar2 = (int *)FUN_00819334(*(undefined4 **)(param_1 + 0x19c),iVar3);
      cVar1 = FUN_0083e0bc(piVar2,extraout_EDX,extraout_ECX,(int)puVar4);
      if (cVar1 != '\0') break;
      iVar3 = iVar3 + -1;
    } while (iVar3 != -1);
  }
  if ((*(int *)(param_1 + 0x198) != 0) &&
     (iVar3 = *(int *)(*(int *)(param_1 + 0x198) + 8) + -1, -1 < iVar3)) {
    do {
      puVar4 = local_18 + 0x14;
      piVar2 = (int *)FUN_00819334(*(undefined4 **)(param_1 + 0x198),iVar3);
      cVar1 = FUN_0083e0bc(piVar2,extraout_EDX_00,extraout_ECX_00,(int)puVar4);
      if (cVar1 != '\0') {
        return 0;
      }
      iVar3 = iVar3 + -1;
    } while (iVar3 != -1);
  }
  return 0;
}

