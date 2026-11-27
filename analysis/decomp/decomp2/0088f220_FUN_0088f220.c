// 0088f220 FUN_0088f220 size=183

undefined4 FUN_0088f220(int param_1,int param_2,int param_3)

{
  ushort *puVar1;
  int iVar2;
  uint uVar3;
  undefined1 local_24;
  int local_20;
  int local_1c;
  ushort *local_18;
  ushort *local_14;
  
  FUN_0088f090();
  local_24 = 0;
  local_20 = 9999;
  local_1c = 9999;
  local_18 = (ushort *)0x63;
  puVar1 = (ushort *)(DAT_008c3a9c + -1);
  if (0 < (int)puVar1) {
    iVar2 = 1;
    local_14 = puVar1;
    do {
      puVar1 = (ushort *)(DAT_008c877c + iVar2 * 10);
      uVar3 = (uint)*puVar1;
      if ((((param_1 <= (int)uVar3) && ((int)(uVar3 - param_1) <= local_20)) &&
          (param_2 <= (int)(uint)puVar1[1])) &&
         ((((int)((uint)puVar1[1] - param_2) <= local_1c && (param_3 <= (int)(uint)(byte)puVar1[2]))
          && ((int)((uint)(byte)puVar1[2] - param_3) <= (int)local_18)))) {
        local_20 = uVar3 - param_1;
        local_1c = (uint)puVar1[1] - param_2;
        puVar1 = (ushort *)((uint)(byte)puVar1[2] - param_3);
        local_24 = (undefined1)iVar2;
        local_18 = puVar1;
      }
      iVar2 = iVar2 + 1;
      local_14 = (ushort *)((int)local_14 + -1);
    } while (local_14 != (ushort *)0x0);
  }
  return CONCAT31((int3)((uint)puVar1 >> 8),local_24);
}

