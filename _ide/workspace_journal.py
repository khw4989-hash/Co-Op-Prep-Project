# 2026-11-06T17:05:15.927501500
import vitis

client = vitis.create_client()
client.set_workspace(path="C:/Co-Op_Prep_Project")

comp = client.create_hls_component(name = "dtmf_decoder",part = "xc7z020clg400-1",cfg_file = ["hls_config.cfg"],template = "empty_hls_component")

comp = client.get_component(name="dtmf_decoder")
comp.run(operation="C_SIMULATION")

cfg = client.get_config_file(path="C:\Co-Op_Prep_Project\dtmf_decoder\hls_config.cfg")

cfg.set_values(key="tb.file", values=["../week_2_hls_static_model/src/dtmf_testbench.c"])

comp.run(operation="C_SIMULATION")

comp.run(operation="C_SIMULATION")

comp.run(operation="C_SIMULATION")

cfg.set_values(key="tb.file", values=["../week_2_hls_static_model/src/dtmf_testbench.c", "../week_2_hls_static_model/src/khw4989_proj4_dtmf_modified.c"])

comp.run(operation="C_SIMULATION")

comp.run(operation="C_SIMULATION")

comp.run(operation="C_SIMULATION")

comp.run(operation="C_SIMULATION")

comp.run(operation="C_SIMULATION")

comp.run(operation="C_SIMULATION")

