# include <systemc.h> 

SC_MODULE(rr_arbiter) {

    sc_in<bool> clk;
    sc_in<bool> reset;
    sc_in<sc_uint<4>> req;
    sc_out<sc_uint<4>> grant; 

    enum State { S0, S1, S2, S3 };
    sc_signal<State> present_state, next_state;

    sc_out<sc_uint<2>> state_out;


    void state_update() {
        while (true){
            wait();
       
            if (reset.read()) {
                present_state = S0;
            }
            else {
            present_state = next_state; 
            }
        }
    }

    void arbiter_logic() {
        state_out.write(present_state.read());

        switch(present_state) {

            case S0: 
                if(req.read()[0]) {
                    grant.write(0b0001);
                    next_state = S1;
                }

                else if(req.read()[1]) {
                    grant.write(0b0010);
                    next_state = S2;
                }

                else if(req.read()[2]) {
                    grant.write(0b0100);
                    next_state = S3;
                } 
                else if(req.read()[3]) {
                    grant.write(0b1000);
                    next_state = S0;
                }
            break;

            case S1: 
                if(req.read()[1]) {
                    grant.write(0b0010);
                    next_state = S2;
                }

                else if(req.read()[2]) {
                    grant.write(0b0100);
                    next_state = S3;
                } 
                else if(req.read()[3]) {
                    grant.write(0b1000);
                    next_state = S0;
                }
                else if (req.read()[0]) {
                    grant.write(0b0001);
                    next_state = S1;
                }
            break;

            case S2:  
                if(req.read()[2]) {
                    grant.write(0b0100);
                    next_state = S3;
                }
                else if(req.read()[3]) {
                    grant.write(0b1000);
                    next_state = S0;
                }
                else if(req.read()[0]) {
                    grant.write(0b0001);
                    next_state = S1;
                }
                else if(req.read()[1]) {
                    grant.write(0b0010);
                    next_state = S2;
                }
            break;

            case S3: 
                if(req.read()[3]) {
                    grant.write(0b1000);
                    next_state = S0;
                }
                else if(req.read()[0]) {
                    grant.write(0b0001);
                    next_state = S1;
                }
                else if(req.read()[1]) {
                    grant.write(0b0010);
                    next_state = S2;
                }
                else if(req.read()[2]) {
                    grant.write(0b0100);
                    next_state = S3;
                }
            break;

            default:
                grant.write(0b0000);       
                next_state = present_state;   
            break;


        };
    }


    SC_CTOR(rr_arbiter){
        SC_THREAD(state_update);
        sensitive << clk.pos();

        SC_METHOD(arbiter_logic);
        sensitive << present_state << req; 
    }

};  



SC_MODULE(NoC) {

    sc_in<sc_uint<4>> req0;
    sc_in<sc_uint<4>> req1;  
    sc_in<sc_uint<4>> req2;  
    sc_in<sc_uint<4>> req3; 

    sc_out<sc_uint<4>> grant0;
    sc_out<sc_uint<4>> grant1; 
    sc_out<sc_uint<4>> grant2; 
    sc_out<sc_uint<4>> grant3;
    
    sc_in<bool> clk;
    sc_in<bool> reset;

    sc_out<sc_uint<2>> arb0_state, arb1_state, arb2_state, arb3_state;

    rr_arbiter arb0, arb1, arb2, arb3;


    SC_CTOR(NoC) : arb0("arb0"), arb1("arb1"), arb2("arb2"), arb3("arb3") {
    
        arb0.clk(clk);
        arb0.reset(reset);
        arb0.req(req0);
        arb0.grant(grant0);
        arb0.state_out(arb0_state);


        arb1.clk(clk);
        arb1.reset(reset);
        arb1.req(req1);
        arb1.grant(grant1);
        arb1.state_out(arb1_state);


        arb2.clk(clk);
        arb2.reset(reset);
        arb2.req(req2);
        arb2.grant(grant2);
        arb2.state_out(arb2_state);


        arb3.clk(clk);
        arb3.reset(reset);
        arb3.req(req3);
        arb3.grant(grant3);
        arb3.state_out(arb3_state);

    }


};


SC_MODULE(NoC_tb) {

    sc_out<sc_uint<4>> req0;
    sc_out<sc_uint<4>> req1;  
    sc_out<sc_uint<4>> req2;  
    sc_out<sc_uint<4>> req3; 

    sc_in<sc_uint<4>> grant0;
    sc_in<sc_uint<4>> grant1; 
    sc_in<sc_uint<4>> grant2; 
    sc_in<sc_uint<4>> grant3;
    
    sc_in<bool> clk;
    sc_out<bool> reset;

    sc_in<sc_uint<2>> arb0_state, arb1_state, arb2_state, arb3_state;


    void driver() {
        reset.write(1);
        wait();
        reset.write(0);
        wait();
        req0.write(1);
        req1.write(5);
        wait();
        req3.write(7);
        wait();
    }

    SC_CTOR(NoC_tb) {
        SC_THREAD(driver);
        sensitive << clk.pos(); 
    }


};

int sc_main(int argc, char* argv[]) {

    sc_signal<sc_uint<4>> req0, grant0;
    sc_signal<sc_uint<4>> req1, grant1; 
    sc_signal<sc_uint<4>> req2, grant2; 
    sc_signal<sc_uint<4>> req3, grant3;
    
    sc_clock clk("clk", 10, SC_NS, 0.5, 0, SC_NS, false);
    sc_signal<bool> reset_sig;

    sc_signal<sc_uint<2>> arb0_state, arb1_state, arb2_state, arb3_state;


    NoC noc_inst ("my_noc");
    NoC_tb noc_tb_inst ("my_noc_tb");


    //connecting NoC ports to signals
    noc_inst.clk(clk);
    noc_inst.reset(reset_sig);

    noc_inst.req0(req0);
    noc_inst.req1(req1);
    noc_inst.req2(req2);
    noc_inst.req3(req3);

    noc_inst.grant0(grant0);
    noc_inst.grant1(grant1);
    noc_inst.grant2(grant2);
    noc_inst.grant3(grant3);

    noc_inst.arb0_state(arb0_state);
    noc_inst.arb1_state(arb1_state);
    noc_inst.arb2_state(arb2_state);
    noc_inst.arb3_state(arb3_state);


    //connecting TB ports to signals
    noc_tb_inst.clk(clk);
    noc_tb_inst.reset(reset_sig);

    noc_tb_inst.req0(req0);
    noc_tb_inst.req1(req1);
    noc_tb_inst.req2(req2);
    noc_tb_inst.req3(req3);

    noc_tb_inst.grant0(grant0);
    noc_tb_inst.grant1(grant1);
    noc_tb_inst.grant2(grant2);
    noc_tb_inst.grant3(grant3);

    noc_tb_inst.arb0_state(arb0_state);
    noc_tb_inst.arb1_state(arb1_state);
    noc_tb_inst.arb2_state(arb2_state);
    noc_tb_inst.arb3_state(arb3_state);


    // Trace file
    sc_trace_file* tf = sc_create_vcd_trace_file("rr_arb_wave");
    sc_trace(tf, clk, "clk");
    sc_trace(tf, reset_sig, "reset");
    sc_trace(tf, req0, "req0");
    sc_trace(tf, req1, "req1");
    sc_trace(tf, req2, "req2");
    sc_trace(tf, req3, "req3");

    sc_trace(tf, grant0, "grant0");
    sc_trace(tf, grant1, "grant1");
    sc_trace(tf, grant2, "grant2");
    sc_trace(tf, grant3, "grant3");

    sc_start(100, SC_NS); 

    sc_close_vcd_trace_file(tf);


    return 0;

};