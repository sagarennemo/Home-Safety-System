import { defineStore } from 'pinia'
import { ref } from 'vue'

export const useAuthStore = defineStore(
  'auth',
  () => {
    const username = ref('')
    const pin = ref('')

    return { username, pin }
  },
  { persist: true },
)

export const useSettingsStore = defineStore(
  'settings',
  () => {
    const isArmed = ref(true)
    const sensors = ref([
      { name: 'Motion detector', enabled: true },
      { name: 'Loudness sensor', enabled: true },
      { name: 'Flame sensor', enabled: true },
      { name: 'Sound sensor', enabled: true },
      { name: 'Temperature and Humidity sensor', enabled: true },
    ])
    const activity = ref([])

    const changeState = () => {
      isArmed.value = !isArmed.value
      activity.value.unshift({
        message: isArmed.value ? 'System was armed' : 'System was disarmed',
        time: new Date().toLocaleTimeString(),
      })
      while (activity.value.length > 5) {
        activity.value.pop()
      }
    }
    return { isArmed, sensors, changeState, activity }
  },
  { persist: true },
)
