import { defineStore } from 'pinia'
import { ref } from 'vue'

export const useSettingsStore = defineStore(
  'settings',
  () => {
    const sensors = ref([
      { id: 'motion', name: 'Motion detector' },
      { id: 'flame', name: 'Flame sensor' },
      { id: 'sound', name: 'Sound sensor' },
      { id: 'temp_and_hum', name: 'Temperature and Humidity sensor' },
    ])

    return {
      sensors,
    }
  },
  { persist: true },
)
