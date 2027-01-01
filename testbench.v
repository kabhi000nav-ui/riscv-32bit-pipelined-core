
`timescale 1ns / 1ps

module tb;

    reg clk;
    reg reset;
    integer i;

    // ============================================
    // DUT
    // ============================================

    datapath dut (
        .clk(clk),
        .reset(reset)
    );

    // ============================================
    // CLOCK: 10 ns period, finite duration
    // ============================================

initial clk = 0;

always #5 clk = ~clk;      // runs forever, 10 ns period

    // ============================================
    // RESET
    // ============================================

    initial begin
        reset = 1;
        #20;
        reset = 0;
    end

    // ============================================
    // 1. STORE INSTRUCTION MONITOR
    // ============================================

    always @(negedge clk) begin

        if (dut.instruction_M != 32'b0 && dut.MemWrite_M) begin

            $display("");
            $display("--------------------------------------------");
            $display("STORE INSTRUCTION DETECTED");

            $display("Instruction    = %h", dut.instruction_M);
            $display("Memory Address = %h", dut.cal_M);
            $display("RD2_E          = %0d", dut.RD2_E);
            $display("RD2_M          = %0d", dut.RD2_M);
            $display("StoreData      = %0d", dut.StoreData);
            $display("x3             = %0d", dut.RF.register[3]);

            $display("--------------------------------------------");
        end
    end

    // ============================================
    // 2. FINAL SW: DECODE STAGE
    // ============================================

    always @(negedge clk) begin

        if (dut.instruction_D == 32'h0030AA23) begin

            $display("");
            $display("========== FINAL SW: DECODE STAGE ==========");

            $display("PC_D          = %h", dut.PC_D);
            $display("Instruction D = %h", dut.instruction_D);

            $display("--------------------------------------------");

            $display("Rs1D          = %0d", dut.instruction_D[19:15]);
            $display("Rs2D          = %0d", dut.instruction_D[24:20]);

            $display("Register x3   = %0d", dut.RF.register[3]);
            $display("RD1           = %0d", dut.RD1);
            $display("RD2           = %0d", dut.RD2);

            $display("--------------------------------------------");

            $display("Stall_D       = %b", dut.Stall_D);
            $display("Stall_F       = %b", dut.Stall_F);
            $display("Flash_D       = %b", dut.Flash_D);
            $display("Flash_E       = %b", dut.Flash_E);

            $display("--------------------------------------------");

            $display("Instruction E = %h", dut.instruction_E);
            $display("Instruction M = %h", dut.instruction_M);
            $display("Instruction W = %h", dut.instruction_W);

            $display("--------------------------------------------");

            $display("RegWrite_W    = %b", dut.RegWrite_W);
            $display("RdW           = %0d", dut.instruction_W[11:7]);
            $display("Result        = %0d", dut.Result);

            $display("============================================");
        end
    end

    // ============================================
    // 3. FINAL SW: EXECUTE STAGE
    // ============================================

    always @(negedge clk) begin

        if (dut.instruction_E == 32'h0030AA23) begin

            $display("");
            $display("========== FINAL SW: EXECUTE STAGE ==========");

            $display("Instruction E = %h", dut.instruction_E);
            $display("Rs2E          = %0d", dut.instruction_E[24:20]);

            $display("RdM           = %0d", dut.instruction_M[11:7]);
            $display("RdW           = %0d", dut.instruction_W[11:7]);

            $display("--------------------------------------------");

            $display("Raw B         = %0d", dut.B);
            $display("forward_B     = %b", dut.forward_B);
            $display("RD2_E         = %0d", dut.RD2_E);

            $display("--------------------------------------------");

            $display("ALUresult_M   = %0d", dut.cal_M);
            $display("Result        = %0d", dut.Result);

            $display("RegWrite_M    = %b", dut.RegWrite_M);
            $display("RegWrite_W    = %b", dut.RegWrite_W);

            $display("x3            = %0d", dut.RF.register[3]);

            $display("============================================");
        end
    end

    // ============================================
    // 4. FINAL SW: MEMORY STAGE
    // ============================================

    always @(negedge clk) begin

        if (dut.instruction_M == 32'h0030AA23 && dut.MemWrite_M) begin

            $display("");
            $display("========== FINAL SW: MEMORY STAGE ==========");

            $display("Instruction M = %h", dut.instruction_M);
            $display("Address       = %h", dut.cal_M);

            $display("RD2_M         = %0d", dut.RD2_M);
            $display("StoreData     = %0d", dut.StoreData);

            $display("x3            = %0d", dut.RF.register[3]);

            $display("============================================");
        end
    end

    // ============================================
    // 5. FINAL CPU STATE
    // ============================================

    initial begin

        // Allow 5000 cycles to complete
        #50005;

        $display("");
        $display("========================================");
        $display("         RISC-V CPU SIMULATION");
        $display("========================================");

        $display("");
        $display("FINAL PROGRAM COUNTER:");
        $display("PC = %h", dut.PC);

        $display("");
        $display("REGISTER FILE:");
        $display("----------------------------------------");

        for (i = 0; i < 32; i = i + 1) begin

            $display("x%0d = %0d (0x%h)",
                     i,
                     dut.RF.register[i],
                     dut.RF.register[i]);

        end

        $display("");
        $display("DATA MEMORY (FIRST 32 WORDS):");
        $display("----------------------------------------");

        for (i = 0; i < 32; i = i + 1) begin

            $display("MEM[%0d] = %0d (0x%h)",
                     i,
                     dut.DM.data_memory[i],
                     dut.DM.data_memory[i]);

        end

        $display("");
        $display("========================================");
        $display("         SIMULATION COMPLETED");
        $display("========================================");

        $finish;

    end

endmodule
