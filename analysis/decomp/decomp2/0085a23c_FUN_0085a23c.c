// 0085a23c FUN_0085a23c size=271

void FUN_0085a23c(int param_1,int *param_2,int param_3)

{
  POINT pt;
  int *piVar1;
  int iVar2;
  BOOL BVar3;
  undefined4 extraout_EDX;
  UINT local_30;
  byte local_2c;
  tagPOINT local_2b;
  POINT local_20;
  int local_18 [2];
  
  FUN_00807668(*(undefined4 *)(param_3 + 8),local_18);
  FUN_00839bd4(param_2,local_18,&local_20.x);
  piVar1 = FUN_00838968(&local_20,CONCAT31((int3)((uint)extraout_EDX >> 8),1));
  iVar2 = thunk_FUN_00857e3d((int)piVar1);
  if ((iVar2 == 0) || (*(char *)(iVar2 + 0x99) == '\0')) {
    FUN_0085a3c8(param_1);
  }
  else {
    if (iVar2 == *(int *)(param_1 + 0x60)) {
      FUN_00807668(*(undefined4 *)(param_3 + 8),local_18);
      FUN_00839bd4(param_2,local_18,&local_20.x);
      pt.y = local_20.y;
      pt.x = local_20.x;
      BVar3 = PtInRect((RECT *)(param_1 + 100),pt);
      if (BVar3 != 0) {
        return;
      }
    }
    local_2c = *(byte *)(param_1 + 0x58);
    if (local_2c == 0) {
      local_30 = *(UINT *)(param_1 + 0x78);
    }
    else {
      local_30 = *(UINT *)(param_1 + 0x80);
    }
    FUN_0083b254(iVar2,0xb041,(uint)local_2c,&local_30);
    if ((local_2c == 0) || (local_30 != 0)) {
      FUN_0085a3c8(param_1);
      *(byte *)(param_1 + 0x58) = local_2c;
      *(int *)(param_1 + 0x60) = iVar2;
      FUN_0085a1d0(param_1,local_30,0);
    }
    else {
      *(byte *)(param_1 + 0x58) = local_2c;
      *(int *)(param_1 + 0x60) = iVar2;
      GetCursorPos(&local_2b);
      FUN_0085a660(param_1,&local_2b.x);
    }
  }
  return;
}

