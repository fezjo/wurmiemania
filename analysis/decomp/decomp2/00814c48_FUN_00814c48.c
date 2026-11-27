// 00814c48 FUN_00814c48 size=113

undefined4 FUN_00814c48(short *param_1)

{
  undefined4 *puVar1;
  int iVar2;
  undefined4 uVar3;
  int *piVar4;
  byte bVar5;
  int aiStack_17f8 [1526];
  int *local_20;
  undefined4 local_1c;
  int aiStack_18 [3];
  
  bVar5 = 0;
  puVar1 = (undefined4 *)thunk_FUN_00814c3d(param_1);
  piVar4 = puVar1 + (uint)bVar5 * -2 + 1;
  local_1c = *puVar1;
  aiStack_18[(uint)bVar5 * -2] = *piVar4;
  aiStack_18[(uint)bVar5 * -2 + (uint)bVar5 * -2 + 1] = piVar4[(uint)bVar5 * -2 + 1];
  (aiStack_18 + (uint)bVar5 * -2 + (uint)bVar5 * -2 + 1)[(uint)bVar5 * -2 + 1] =
       (piVar4 + (uint)bVar5 * -2 + 1)[(uint)bVar5 * -2 + 1];
  if ((ushort)local_1c < 0x10f) {
    if (((ushort)local_1c != 0) &&
       (((puVar1 = (undefined4 *)CONCAT22((short)((uint)puVar1 >> 0x10),(ushort)local_1c),
         (ushort)local_1c != 9 && ((ushort)local_1c != 0xd)) || (aiStack_18[1] != 0)))) {
      return 0;
    }
    uVar3 = CONCAT31((int3)((uint)puVar1 >> 8),1);
  }
  else {
    iVar2 = FUN_00815094(CONCAT22((short)((uint)param_1 >> 0x10),(ushort)local_1c),
                         aiStack_17f8 + 0x5f6);
    if ((char)iVar2 == '\0') {
      uVar3 = 0;
    }
    else {
      uVar3 = (**(code **)(*local_20 + 0x14))(local_20,&local_1c);
    }
  }
  return uVar3;
}

