// 0086a08c FUN_0086a08c size=121

void FUN_0086a08c(int param_1,int param_2,int param_3)

{
  int iVar1;
  undefined4 uVar2;
  uint uVar3;
  undefined4 *puVar4;
  
  iVar1 = *(int *)(param_1 + 0x20);
  if (iVar1 == 4) {
    iVar1 = *(int *)(param_1 + 0x1c);
    uVar2 = *(undefined4 *)(iVar1 + param_2 * 4);
    *(undefined4 *)(iVar1 + param_2 * 4) = *(undefined4 *)(iVar1 + param_3 * 4);
    *(undefined4 *)(iVar1 + param_3 * 4) = uVar2;
  }
  else {
    puVar4 = (undefined4 *)FUN_0086a048(param_1);
    FUN_00802944((undefined4 *)(*(int *)(param_1 + 0x1c) + param_2 * iVar1),puVar4,
                 *(uint *)(param_1 + 0x20));
    uVar3 = *(uint *)(param_1 + 0x20);
    FUN_00802944((undefined4 *)(*(int *)(param_1 + 0x1c) + param_3 * uVar3),
                 (undefined4 *)(*(int *)(param_1 + 0x1c) + param_2 * uVar3),uVar3);
    puVar4 = (undefined4 *)FUN_0086a048(param_1);
    FUN_00802944(puVar4,(undefined4 *)
                        (*(int *)(param_1 + 0x1c) + param_3 * *(uint *)(param_1 + 0x20)),
                 *(uint *)(param_1 + 0x20));
  }
  return;
}

