import { defineStore } from 'pinia'
import { ref } from 'vue'

export const useAuthStore = defineStore(
  'auth',
  () => {
    const username = ref('')
    const householdMembers = ref([])
    const name = ref('')
    const email = ref('')
    const householdId = ref(null)

    function logout() {
      username.value = ''
      name.value = ''
      email.value = ''
      householdId.value = null
      householdMembers.value = []
    }

    return { username, name, householdMembers, householdId, logout }
  },
  { persist: true },
)
