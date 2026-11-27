// 00853dc0 FUN_00853dc0 size=852

void FUN_00853dc0(int *param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int local_24;
  int local_1c;
  int local_18;
  int local_14;
  
  if ((*(char *)((int)param_1 + 0x231) != '\0') && (*(int *)(DAT_008c5bdc + 0x44) != 0)) {
    local_24 = 0;
    if (*(char *)((int)param_1 + 0x231) == '\x02') {
      iVar1 = FUN_008537d8(*(int **)(DAT_008c5bdc + 0x44));
      local_24 = *(int *)(iVar1 + 4);
    }
    else if ((*(char *)((int)param_1 + 0x231) == '\x03') && (*(int *)(DAT_008c5be0 + 0x68) != 0)) {
      iVar1 = FUN_008537d8(*(int **)(DAT_008c5be0 + 0x68));
      local_24 = *(int *)(iVar1 + 4);
    }
    else if (*(char *)((int)param_1 + 0x231) == '\x01') {
      iVar1 = FUN_00857238(DAT_008c5be0,0);
      local_24 = *(int *)(iVar1 + 4);
    }
    iVar1 = FUN_008537d8(param_1);
    iVar1 = *(int *)(iVar1 + 4);
    local_14 = FUN_0085724c(DAT_008c5be0);
    if (-1 < local_14 + -1) {
      iVar9 = 0;
      do {
        iVar2 = FUN_00857238(DAT_008c5be0,iVar9);
        if ((*(int *)(iVar2 + 4) == local_24) && (local_24 != iVar1)) {
          iVar2 = FUN_0085724c(DAT_008c5be0);
          if (-1 < iVar2 + -1) {
            local_1c = 0;
            do {
              iVar3 = FUN_00857238(DAT_008c5be0,local_1c);
              if (*(int *)(iVar3 + 4) == iVar1) {
                if ((char)param_1[0x8c] == '\x04') {
                  iVar3 = param_1[0x13];
                  uVar4 = FUN_00857238(DAT_008c5be0,iVar9);
                  iVar5 = FUN_00856f3c(uVar4);
                  uVar4 = FUN_00857238(DAT_008c5be0,iVar9);
                  iVar6 = FUN_00856f20(uVar4);
                  iVar7 = iVar6 - iVar3 >> 1;
                  if (iVar7 < 0) {
                    iVar7 = iVar7 + (uint)((iVar6 - iVar3 & 1U) != 0);
                  }
                  uVar4 = FUN_00857238(DAT_008c5be0,iVar9);
                  iVar3 = FUN_00856f08(uVar4);
                  uVar4 = FUN_00857238(DAT_008c5be0,iVar9);
                  iVar6 = FUN_00856f54(uVar4);
                  iVar8 = iVar6 - param_1[0x12] >> 1;
                  if (iVar8 < 0) {
                    iVar8 = iVar8 + (uint)((iVar6 - param_1[0x12] & 1U) != 0);
                  }
                  (**(code **)(*param_1 + 0x84))(param_1,iVar3 + iVar8,iVar5 + iVar7);
                }
                else if ((char)param_1[0x8c] == '\x06') {
                  iVar3 = param_1[0x13];
                  uVar4 = FUN_00857238(DAT_008c5be0,iVar9);
                  iVar5 = FUN_00856f3c(uVar4);
                  uVar4 = FUN_00857238(DAT_008c5be0,iVar9);
                  iVar6 = FUN_00856f20(uVar4);
                  iVar7 = iVar6 - iVar3 >> 1;
                  if (iVar7 < 0) {
                    iVar7 = iVar7 + (uint)((iVar6 - iVar3 & 1U) != 0);
                  }
                  uVar4 = FUN_00857238(DAT_008c5be0,iVar9);
                  iVar3 = FUN_00856f08(uVar4);
                  uVar4 = FUN_00857238(DAT_008c5be0,iVar9);
                  iVar6 = FUN_00856f54(uVar4);
                  iVar8 = iVar6 - param_1[0x12] >> 1;
                  if (iVar8 < 0) {
                    iVar8 = iVar8 + (uint)((iVar6 - param_1[0x12] & 1U) != 0);
                  }
                  (**(code **)(*param_1 + 0x84))(param_1,iVar3 + iVar8,iVar5 + iVar7);
                }
                else {
                  uVar4 = FUN_00857238(DAT_008c5be0,iVar9);
                  iVar5 = FUN_00856f08(uVar4);
                  iVar3 = param_1[0x10];
                  uVar4 = FUN_00857238(DAT_008c5be0,local_1c);
                  iVar6 = FUN_00856f08(uVar4);
                  iVar6 = (iVar5 + iVar3) - iVar6;
                  uVar4 = FUN_00857238(DAT_008c5be0,iVar9);
                  iVar3 = FUN_00856f08(uVar4);
                  uVar4 = FUN_00857238(DAT_008c5be0,iVar9);
                  iVar5 = FUN_00856f54(uVar4);
                  if (iVar3 + iVar5 < param_1[0x12] + iVar6) {
                    uVar4 = FUN_00857238(DAT_008c5be0,iVar9);
                    iVar3 = FUN_00856f08(uVar4);
                    uVar4 = FUN_00857238(DAT_008c5be0,iVar9);
                    iVar5 = FUN_00856f54(uVar4);
                    iVar6 = (iVar3 + iVar5) - param_1[0x12];
                  }
                  uVar4 = FUN_00857238(DAT_008c5be0,iVar9);
                  local_18 = FUN_00856f3c(uVar4);
                  local_18 = local_18 + param_1[0x11];
                  uVar4 = FUN_00857238(DAT_008c5be0,local_1c);
                  iVar3 = FUN_00856f3c(uVar4);
                  local_18 = local_18 - iVar3;
                  uVar4 = FUN_00857238(DAT_008c5be0,iVar9);
                  iVar3 = FUN_00856f3c(uVar4);
                  uVar4 = FUN_00857238(DAT_008c5be0,iVar9);
                  iVar5 = FUN_00856f20(uVar4);
                  if (iVar3 + iVar5 < local_18 + param_1[0x13]) {
                    uVar4 = FUN_00857238(DAT_008c5be0,iVar9);
                    iVar3 = FUN_00856f3c(uVar4);
                    uVar4 = FUN_00857238(DAT_008c5be0,iVar9);
                    iVar5 = FUN_00856f20(uVar4);
                    local_18 = (iVar3 + iVar5) - param_1[0x13];
                  }
                  (**(code **)(*param_1 + 0x84))(param_1,iVar6,local_18,param_1[0x13],param_1[0x12])
                  ;
                }
              }
              local_1c = local_1c + 1;
              iVar2 = iVar2 + -1;
            } while (iVar2 != 0);
          }
        }
        iVar9 = iVar9 + 1;
        local_14 = local_14 + -1;
      } while (local_14 != 0);
    }
  }
  return;
}

