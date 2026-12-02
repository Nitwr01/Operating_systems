total_runtime = 60.0
page_faults = 15000
fault_service_ms = 2.0

fault_overhead = page_faults * fault_service_ms / 1000
normal_execution = total_runtime - fault_overhead

new_faults = page_faults // 2
new_fault_overhead = new_faults * fault_service_ms / 1000
new_runtime = normal_execution + new_fault_overhead

print(f"Original page-fault overhead: {fault_overhead:.1f} seconds")
print(f"Normal execution time: {normal_execution:.1f} seconds")
print(f"New page-fault count: {new_faults}")
print(f"New page-fault overhead: {new_fault_overhead:.1f} seconds")
print(f"Estimated new runtime: {new_runtime:.1f} seconds")
