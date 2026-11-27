// 0081c7b0 FUN_0081c7b0 size=119

void FUN_0081c7b0(int param_1,int *param_2)

{
  char cVar1;
  int iVar2;
  int *piVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_1c;
  undefined1 *puStack_18;
  undefined1 *puStack_14;
  undefined4 local_8;
  
  puStack_14 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = (int *)0x0;
  puStack_18 = &LAB_0081c827;
  uStack_1c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1c;
  FUN_008062d4(&local_8);
  if (param_2 != (int *)0x0) {
    iVar2 = FUN_008154c4(*(int *)**(undefined4 **)(param_1 + 0xc));
    piVar3 = FUN_008062d4(&local_8);
    cVar1 = FUN_0080decc(param_2,(int *)(iVar2 + 5),piVar3);
    if (cVar1 == '\0') {
      FUN_008062d4(&local_8);
    }
  }
  FUN_0081617c(*(int **)(param_1 + 4),*(int *)(param_1 + 0xc),local_8);
  *in_FS_OFFSET = uStack_1c;
  puStack_14 = &LAB_0081c82e;
  puStack_18 = (undefined1 *)0x81c826;
  FUN_008062d4(&local_8);
  return;
}

