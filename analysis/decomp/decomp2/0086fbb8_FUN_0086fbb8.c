// 0086fbb8 FUN_0086fbb8 size=168

char FUN_0086fbb8(int param_1,int param_2)

{
  char cVar1;
  int *piVar2;
  undefined4 uVar3;
  undefined4 *puVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  char local_14;
  
  local_14 = '\x01';
  cVar1 = (**(code **)(param_2 + 0x2c))(param_2,param_1);
  if (cVar1 == '\0') {
    local_14 = '\0';
  }
  else {
    cVar1 = (**(code **)(param_2 + 0x28))();
    if ((cVar1 != '\0') && (iVar6 = *(int *)(param_1 + 0xc), -1 < iVar6 + -1)) {
      iVar7 = 0;
      do {
        piVar2 = (int *)FUN_0086f9d0(param_1,iVar7);
        uVar3 = FUN_00803d10(piVar2,param_2);
        if ((char)uVar3 != '\0') {
          local_14 = '\0';
          break;
        }
        iVar7 = iVar7 + 1;
        iVar6 = iVar6 + -1;
      } while (iVar6 != 0);
    }
    if ((local_14 != '\0') && (iVar6 = *(int *)(param_1 + 0xc), -1 < iVar6 + -1)) {
      iVar7 = 0;
      do {
        puVar4 = (undefined4 *)FUN_0086f9d0(param_1,iVar7);
        iVar5 = FUN_00803acc(puVar4);
        cVar1 = (**(code **)(iVar5 + 0x28))();
        if ((cVar1 != '\0') && (uVar3 = thunk_FUN_00803db4(param_2,iVar5), (char)uVar3 != '\0')) {
          return '\0';
        }
        iVar7 = iVar7 + 1;
        iVar6 = iVar6 + -1;
      } while (iVar6 != 0);
    }
  }
  return local_14;
}

