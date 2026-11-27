// 00856b4c FUN_00856b4c size=215

void FUN_00856b4c(int *param_1,int *param_2,undefined4 param_3)

{
  char cVar1;
  int iVar2;
  undefined4 uVar3;
  undefined *puVar4;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  int iVar5;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  uint *local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
  local_10 = (uint *)0x0;
  puStack_20 = &LAB_00856c23;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  local_c = param_3;
  local_8 = param_2;
  iVar2 = FUN_0083f324((int)param_1);
  if (iVar2 == 1) {
    iVar2 = FUN_0083a020((int)local_8);
    FUN_00804a24((int *)&local_10,(undefined4 *)0x0,iVar2 + 1);
    uVar3 = FUN_00804bf4((int)local_10);
    puVar4 = FUN_00804df4((undefined *)local_10);
    FUN_0083a030((int)local_8,puVar4,uVar3);
    iVar2 = FUN_00804bf4((int)local_10);
    if (0 < iVar2) {
      iVar5 = 1;
      do {
        cVar1 = *(char *)((int)local_10 + iVar5 + -1);
        if ((cVar1 == '\n') || (cVar1 == '\r')) {
          FUN_00804f80((int *)&local_10,iVar5 - 1);
          break;
        }
        iVar5 = iVar5 + 1;
        iVar2 = iVar2 + -1;
      } while (iVar2 != 0);
    }
    FUN_0083a0dc((int)param_1,local_10);
  }
  FUN_0083f190(param_1,local_8);
  FUN_008395d0(local_8,CONCAT31((int3)((uint)extraout_EDX >> 8),5),extraout_ECX);
  if ((*(byte *)(param_1 + 7) & 1) == 0) {
    FUN_00852c88(param_1,CONCAT31((int3)((uint)extraout_EDX_00 >> 8),1),extraout_ECX_00);
  }
  *in_FS_OFFSET = uStack_24;
  puStack_1c = &LAB_00856c2a;
  puStack_20 = (undefined1 *)0x856c22;
  FUN_00804934((int *)&local_10);
  return;
}

