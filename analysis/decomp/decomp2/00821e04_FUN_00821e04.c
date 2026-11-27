// 00821e04 FUN_00821e04 size=105

void FUN_00821e04(int param_1,int *param_2)

{
  undefined4 local_8;
  
  local_8 = 0;
  if (param_2[8] != 0) {
    local_8 = *(undefined4 *)(param_2[8] + 0x18);
  }
  (**(code **)(*param_2 + 4))
            (param_2,&DAT_00821e78,*(short *)(param_1 + 0x18) != (short)local_8,&LAB_00821bd8,
             param_1,&LAB_00821bb0,param_1);
  (**(code **)(*param_2 + 4))
            (param_2,&DAT_00821e88,local_8._2_2_ != *(short *)(param_1 + 0x1a),&LAB_00821be4,param_1
             ,&LAB_00821bc4,param_1);
  return;
}

