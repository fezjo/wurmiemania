// 0082a384 FUN_0082a384 size=129

undefined4 FUN_0082a384(int param_1)

{
  ushort uVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 unaff_EBX;
  undefined3 uVar5;
  undefined4 uVar4;
  
  uVar5 = (undefined3)((uint)unaff_EBX >> 8);
  uVar4 = CONCAT31(uVar5,8);
  uVar3 = FUN_0082a304(param_1);
  if ((char)uVar3 == '\x01') {
    uVar4 = 0;
  }
  else {
    iVar2 = *(int *)(param_1 + 0x28);
    uVar1 = *(ushort *)(iVar2 + 0x3e);
    if (uVar1 < 0x11) {
      if (uVar1 == 0x10) {
        if (*(int *)(iVar2 + 0x40) == 0) {
          uVar4 = CONCAT31(uVar5,4);
        }
        else if ((*(int *)(iVar2 + 0x40) == 3) && (*(int *)(iVar2 + 0x5c) == 0x7e0)) {
          uVar4 = CONCAT31(uVar5,5);
        }
      }
      else if (uVar1 == 1) {
        uVar4 = CONCAT31(uVar5,1);
      }
      else if (uVar1 == 4) {
        uVar4 = CONCAT31(uVar5,2);
      }
      else if (uVar1 == 8) {
        uVar4 = CONCAT31(uVar5,3);
      }
    }
    else if (uVar1 == 0x18) {
      uVar4 = CONCAT31(uVar5,6);
    }
    else if ((uVar1 == 0x20) && (*(int *)(iVar2 + 0x40) == 0)) {
      uVar4 = CONCAT31(uVar5,7);
    }
  }
  return uVar4;
}

